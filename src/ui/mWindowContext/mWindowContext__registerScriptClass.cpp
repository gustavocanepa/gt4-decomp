typedef int s32;

extern s32 D_00619378;

extern "C" void mWindowContext__registerNatives(s32 arg0);

extern "C" void mWindowContext__registerScriptClass(void) {
    mWindowContext__registerNatives(D_00619378);
}
