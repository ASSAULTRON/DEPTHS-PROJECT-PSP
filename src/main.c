#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>

PSP_MODULE_INFO("DEPTHS", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

static int exit_callback(int arg1, int arg2, void *common)
{
    (void)arg1; (void)arg2; (void)common;
    sceKernelExitGame();
    return 0;
}

static int callback_thread(SceSize args, void *argp)
{
    (void)args; (void)argp;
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

int main(void)
{
    SceCtrlData pad;
    const char *input = "NONE";

    setup_callbacks();
    pspDebugScreenInit();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    for (;;) {
        sceCtrlPeekBufferPositive(&pad, 1);
        input = "NONE";
        if (pad.Buttons & PSP_CTRL_UP) input = "UP";
        else if (pad.Buttons & PSP_CTRL_DOWN) input = "DOWN";
        else if (pad.Buttons & PSP_CTRL_LEFT) input = "LEFT";
        else if (pad.Buttons & PSP_CTRL_RIGHT) input = "RIGHT";
        else if (pad.Buttons & PSP_CTRL_CROSS) input = "CROSS";
        else if (pad.Buttons & PSP_CTRL_CIRCLE) input = "CIRCLE";

        pspDebugScreenSetXY(0, 0);
        pspDebugScreenSetTextColor(0xFFFFFFFF);
        pspDebugScreenPrintf("DEPTHS - PSP SURVIVAL PROJECT\n");
        pspDebugScreenPrintf("--------------------------------\n");
        pspDebugScreenPrintf("Milestone 0: boot and input\n\n");
        pspDebugScreenPrintf("Last detected input: %s\n", input);
        pspDebugScreenPrintf("\nD-pad: test directions\nCross/Circle: test buttons\n");
        pspDebugScreenPrintf("\nNext: tile map and player movement\n");
        sceDisplayWaitVblankStart();
    }
    return 0;
}
