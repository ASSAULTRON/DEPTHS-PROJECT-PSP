#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>

#include "worldgen.h"

PSP_MODULE_INFO("DEPTHS", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

typedef enum {
    SCREEN_TITLE,
    SCREEN_CHARACTER,
    SCREEN_WORLD,
    SCREEN_OPTIONS,
    SCREEN_GAME
} AppScreen;

static WorldMap world;
static AppScreen screen = SCREEN_TITLE;
static int menu_choice = 0;
static int character_choice = 0;
static int player_x = 2;
static int player_y = 2;
static unsigned int world_turn = 0;
static unsigned int selected_seed = 0;
static const char *character_name = "Survivor";

/* Four core attributes. Everyone starts at 8; the player distributes 8 points. */
static int stats[4] = { 8, 8, 8, 8 };
static int points_left = 8;
static const char *stat_names[4] = { "Strength", "Dexterity", "Intelligence", "Perception" };

static int exit_callback(int arg1, int arg2, void *common)
{
    (void)arg1;
    (void)arg2;
    (void)common;
    sceKernelExitGame();
    return 0;
}

static int callback_thread(SceSize args, void *argp)
{
    int cb;
    (void)args;
    (void)argp;
    cb = sceKernelCreateCallback("DEPTHS_ExitCallback", exit_callback, 0);
    if (cb >= 0) sceKernelRegisterExitCallback(cb);
    sceKernelSleepThreadCB();
    return 0;
}

static void setup_callbacks(void)
{
    int thid = sceKernelCreateThread("DEPTHS_CallbackThread",
        callback_thread, 0x11, 0x1000, PSP_THREAD_ATTR_USER, 0);
    if (thid >= 0) sceKernelStartThread(thid, 0, 0);
}

static void draw_title(void)
{
    pspDebugScreenClear();
    pspDebugScreenSetXY(0, 2);
    pspDebugScreenPrintf("============================================================\n");
    pspDebugScreenPrintf("                         D E P T H S\n");
    pspDebugScreenPrintf("              A procedural survival sandbox\n");
    pspDebugScreenPrintf("============================================================\n\n");
    pspDebugScreenPrintf("  %s New Game\n", menu_choice == 0 ? ">" : " ");
    pspDebugScreenPrintf("  %s Continue  [not available yet]\n", menu_choice == 1 ? ">" : " ");
    pspDebugScreenPrintf("  %s Options\n", menu_choice == 2 ? ">" : " ");
    pspDebugScreenPrintf("  %s Exit\n\n", menu_choice == 3 ? ">" : " ");
    pspDebugScreenPrintf("D-pad: select     X: confirm\n");
    pspDebugScreenPrintf("\nA world of forests, roads, settlements and danger awaits.");
}

static void draw_character_creation(void)
{
    int i;
    pspDebugScreenClear();
    pspDebugScreenSetXY(0, 1);
    pspDebugScreenPrintf("========== CHARACTER CREATION ==========\n\n");
    pspDebugScreenPrintf("Name: %s  (name entry will be added later)\n\n", character_name);
    pspDebugScreenPrintf("Distribute your starting attribute points.\n");
    pspDebugScreenPrintf("Base: 8 each | Range: 6-12 | Points left: %d\n\n",
        points_left);

    for (i = 0; i < 4; ++i) {
        pspDebugScreenPrintf(" %s %s: %2d\n",
            character_choice == i ? ">" : " ",
            stat_names[i], stats[i]);
    }

    pspDebugScreenPrintf("\nD-pad UP/DOWN: choose attribute\n");
    pspDebugScreenPrintf("LEFT/RIGHT: decrease/increase selected attribute\n");
    pspDebugScreenPrintf("X: continue to world creation   O: back");
}

static void draw_world_creation(void)
{
    pspDebugScreenClear();
    pspDebugScreenSetXY(0, 2);
    pspDebugScreenPrintf("========== WORLD CREATION ==========\n\n");
    pspDebugScreenPrintf("World seed: %08X\n\n", selected_seed);
    pspDebugScreenPrintf("The seed determines the generated terrain.\n");
    pspDebugScreenPrintf("The same seed always creates the same starting map.\n\n");
    pspDebugScreenPrintf("Current generator includes:\n");
    pspDebugScreenPrintf(" - Forest patches and open fields\n");
    pspDebugScreenPrintf(" - Winding river and river banks\n");
    pspDebugScreenPrintf(" - Roads and a small settlement\n\n");
    pspDebugScreenPrintf("SQUARE: generate another seed\n");
    pspDebugScreenPrintf("X: create world and start   O: back");
}

static void draw_options(void)
{
    pspDebugScreenClear();
    pspDebugScreenSetXY(0, 3);
    pspDebugScreenPrintf("=============== OPTIONS ===============\n\n");
    pspDebugScreenPrintf("Controls\n");
    pspDebugScreenPrintf(" - D-pad: navigate menus and move\n");
    pspDebugScreenPrintf(" - X: confirm / interact\n");
    pspDebugScreenPrintf(" - O: go back\n");
    pspDebugScreenPrintf(" - SQUARE: reroll world seed\n\n");
    pspDebugScreenPrintf("More settings will arrive in a later milestone.\n\n");
    pspDebugScreenPrintf("O or X: return to title");
}

static void draw_world(void)
{
    int x, y;

    pspDebugScreenClear();
    pspDebugScreenSetXY(0, 0);
    pspDebugScreenPrintf("DEPTHS | SEEDED WORLD\n");
    pspDebugScreenPrintf("Seed: %08X  Turn: %u  Pos: %d,%d\n",
        world.seed, world_turn, player_x, player_y);
    pspDebugScreenPrintf("%s  STR:%d DEX:%d INT:%d PER:%d\n\n",
        character_name, stats[0], stats[1], stats[2], stats[3]);

    for (y = 0; y < WORLD_HEIGHT; ++y) {
        for (x = 0; x < WORLD_WIDTH; ++x) {
            char tile = world.tiles[y][x];
            pspDebugScreenPrintf("%c",
                (x == player_x && y == player_y) ? '@' : tile);
        }
        pspDebugScreenPrintf("\n");
    }

    pspDebugScreenPrintf("\nD-pad: move   HOME: system menu\n");
    pspDebugScreenPrintf("@ You  T Forest  ~ River  , Bank  = Road  H Building  . Field\n");
}

static void try_move(int dx, int dy)
{
    int next_x = player_x + dx;
    int next_y = player_y + dy;
    char tile;

    if (next_x < 0 || next_x >= WORLD_WIDTH ||
        next_y < 0 || next_y >= WORLD_HEIGHT)
        return;

    tile = world.tiles[next_y][next_x];
    if (tile == 'T' || tile == '~' || tile == 'H')
        return;

    player_x = next_x;
    player_y = next_y;
    world_turn++;
}

static void reset_character(void)
{
    int i;
    for (i = 0; i < 4; ++i) stats[i] = 8;
    points_left = 8;
    character_choice = 0;
}

static void begin_world(void)
{
    int x, y;
    int found_start = 0;
    worldgen_generate(&world, selected_seed);
    player_x = 2;
    player_y = 2;
    world_turn = 0;

    /* Find a traversable starting tile if the initial coordinate is blocked. */
    if (world.tiles[player_y][player_x] == 'T' ||
        world.tiles[player_y][player_x] == '~' ||
        world.tiles[player_y][player_x] == 'H') {
        for (y = 1; y < WORLD_HEIGHT - 1 && !found_start; ++y) {
            for (x = 1; x < WORLD_WIDTH - 1; ++x) {
                char t = world.tiles[y][x];
                if (t != 'T' && t != '~' && t != 'H') {
                    player_x = x;
                    player_y = y;
                    found_start = 1;
                    break;
                }
            }
        }
    }
    screen = SCREEN_GAME;
}

static void handle_title(unsigned int pressed)
{
    if (pressed & PSP_CTRL_UP) {
        menu_choice = (menu_choice + 3) % 4;
    } else if (pressed & PSP_CTRL_DOWN) {
        menu_choice = (menu_choice + 1) % 4;
    } else if (pressed & PSP_CTRL_CROSS) {
        if (menu_choice == 0) {
            reset_character();
            screen = SCREEN_CHARACTER;
        } else if (menu_choice == 2) {
            screen = SCREEN_OPTIONS;
        } else if (menu_choice == 3) {
            sceKernelExitGame();
        }
    }
}

static void handle_character(unsigned int pressed)
{
    if (pressed & PSP_CTRL_UP) {
        character_choice = (character_choice + 3) % 4;
    } else if (pressed & PSP_CTRL_DOWN) {
        character_choice = (character_choice + 1) % 4;
    } else if (pressed & PSP_CTRL_LEFT) {
        if (stats[character_choice] > 6) {
            stats[character_choice]--;
            points_left++;
        }
    } else if (pressed & PSP_CTRL_RIGHT) {
        if (points_left > 0 && stats[character_choice] < 12) {
            stats[character_choice]++;
            points_left--;
        }
    } else if (pressed & PSP_CTRL_CIRCLE) {
        screen = SCREEN_TITLE;
    } else if (pressed & PSP_CTRL_CROSS) {
        screen = SCREEN_WORLD;
        selected_seed = sceKernelGetSystemTimeLow() ^ 0xD3E7A5u;
        if (selected_seed == 0) selected_seed = 1;
    }
}

static void handle_world_creation(unsigned int pressed)
{
    if (pressed & PSP_CTRL_SQUARE) {
        selected_seed = (selected_seed * 1664525u) + 1013904223u;
        if (selected_seed == 0) selected_seed = 1;
    } else if (pressed & PSP_CTRL_CIRCLE) {
        screen = SCREEN_CHARACTER;
    } else if (pressed & PSP_CTRL_CROSS) {
        begin_world();
    }
}

int main(void)
{
    SceCtrlData pad;
    unsigned int previous_buttons = 0;

    setup_callbacks();
    pspDebugScreenInit();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    for (;;) {
        unsigned int pressed;

        sceCtrlPeekBufferPositive(&pad, 1);
        pressed = pad.Buttons & ~previous_buttons;
        previous_buttons = pad.Buttons;

        switch (screen) {
        case SCREEN_TITLE:
            handle_title(pressed);
            draw_title();
            break;
        case SCREEN_CHARACTER:
            handle_character(pressed);
            draw_character_creation();
            break;
        case SCREEN_WORLD:
            handle_world_creation(pressed);
            draw_world_creation();
            break;
        case SCREEN_OPTIONS:
            if (pressed & (PSP_CTRL_CIRCLE | PSP_CTRL_CROSS))
                screen = SCREEN_TITLE;
            draw_options();
            break;
        case SCREEN_GAME:
            if (pressed & PSP_CTRL_UP) try_move(0, -1);
            else if (pressed & PSP_CTRL_DOWN) try_move(0, 1);
            else if (pressed & PSP_CTRL_LEFT) try_move(-1, 0);
            else if (pressed & PSP_CTRL_RIGHT) try_move(1, 0);
            draw_world();
            break;
        }

        sceDisplayWaitVblankStart();
    }

    return 0;
}
