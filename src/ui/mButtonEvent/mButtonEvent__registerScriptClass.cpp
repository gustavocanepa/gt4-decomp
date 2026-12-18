typedef int s32;

extern s32 D_006194D0;

extern "C" void mButtonEvent__registerNatives(s32 arg0);

extern "C" void mButtonEvent__registerScriptClass(void) {
    mButtonEvent__registerNatives(D_006194D0);
}
