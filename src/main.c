#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>

#include "worldgen.h"

PSP_MODULE_INFO("DEPTHS", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

static WorldMap world;
static int player_x = 2;
static int player_y = 2;
static unsigned int world_turn = 0;

/* Fixed during this milestone: changing the seed creates another world. */
#define WORLD_SEED 0xD3E7A5u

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
    (void)args;
    (void)argp;
    int cb = sceKernelCreateCallback("DEPTHS_ExitCallback", exit_callback, 0);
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

static void draw_world(void)
{
    int x, y;

    pspDebugScreenClear();
    pspDebugScreenSetXY(0, 0);
    pspDebugScreenSetTextColor(0xFFFFFFFF);
    pspDebugScreenPrintf("DEPTHS | SEEDED WORLD GENERATOR\n");
    pspDebugScreenPrintf("Seed: %08X  Turn: %u  Pos: %d,%d\n\n",
        world.seed, world_turn, player_x, player_y);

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

int main(void)
{
    SceCtrlData pad;
    unsigned int previous_buttons = 0;

    setup_callbacks();
    pspDebugScreenInit();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    worldgen_generate(&world, WORLD_SEED);

    /* Start on the map's north-west side; search for open ground if needed. */
    while (world.tiles[player_y][player_x] == 'T' ||
           world.tiles[player_y][player_x] == '~' ||
           world.tiles[player_y][player_x] == 'H') {
        player_x++;
        if (player_x >= WORLD_WIDTH) {
            player_x = 1;
            player_y++;
            if (player_y >= WORLD_HEIGHT) player_y = 1;
        }
    }

    for (;;) {
        unsigned int pressed;

        sceCtrlPeekBufferPositive(&pad, 1);
        pressed = pad.Buttons & ~previous_buttons;
        previous_buttons = pad.Buttons;

        if (pressed & PSP_CTRL_UP) try_move(0, -1);
        else if (pressed & PSP_CTRL_DOWN) try_move(0, 1);
        else if (pressed & PSP_CTRL_LEFT) try_move(-1, 0);
        else if (pressed & PSP_CTRL_RIGHT) try_move(1, 0);

        draw_world();
        sceDisplayWaitVblankStart();
    }

    return 0;
}
