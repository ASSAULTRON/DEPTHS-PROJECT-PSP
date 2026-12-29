#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>

#define MAP_WIDTH 21
#define MAP_HEIGHT 13

PSP_MODULE_INFO("DEPTHS", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

static const char world[MAP_HEIGHT][MAP_WIDTH + 1] = {
    "#####################",
    "#.....T.............#",
    "#..##...............#",
    "#..##.....####......#",
    "#.............T.....#",
    "#.....=====.........#",
    "#.....=====.........#",
    "#..............##...#",
    "#..T...........##...#",
    "#.................T.#",
    "#.......####........#",
    "#...................#",
    "#####################"
};

static int player_x = 2;
static int player_y = 2;
static unsigned int world_turn = 0;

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

    if (next_x < 0 || next_x >= MAP_WIDTH ||
        next_y < 0 || next_y >= MAP_HEIGHT) {
        return;
    }

    tile = world[next_y][next_x];
    if (tile == '#' || tile == 'T' || tile == '\0') {
        return;
    }

    player_x = next_x;
    player_y = next_y;
    world_turn++;
}

static void draw_world(void)
{
    int x;
    int y;

    pspDebugScreenSetXY(0, 0);
    pspDebugScreenSetTextColor(0xFFFFFFFF);
    pspDebugScreenPrintf("DEPTHS | FIRST TEST WORLD\n");
    pspDebugScreenPrintf("Turn: %u   Position: %d, %d\n\n",
        world_turn, player_x, player_y);

    for (y = 0; y < MAP_HEIGHT; y++) {
        for (x = 0; x < MAP_WIDTH; x++) {
            char tile = world[y][x];
            if (x == player_x && y == player_y) {
                pspDebugScreenPrintf("@");
            } else if (tile == '#') {
                pspDebugScreenPrintf("#");
            } else if (tile == 'T') {
                pspDebugScreenPrintf("T");
            } else if (tile == '=') {
                pspDebugScreenPrintf("=");
            } else {
                pspDebugScreenPrintf(".");
            }
        }
        pspDebugScreenPrintf("\n");
    }

    pspDebugScreenPrintf("\nD-pad: move   START: exit\n");
    pspDebugScreenPrintf("@ You   # Wall   T Tree   = Road   . Grass\n");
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

        if (pressed & PSP_CTRL_UP) try_move(0, -1);
        else if (pressed & PSP_CTRL_DOWN) try_move(0, 1);
        else if (pressed & PSP_CTRL_LEFT) try_move(-1, 0);
        else if (pressed & PSP_CTRL_RIGHT) try_move(1, 0);

        draw_world();
        sceDisplayWaitVblankStart();
    }

    return 0;
}
