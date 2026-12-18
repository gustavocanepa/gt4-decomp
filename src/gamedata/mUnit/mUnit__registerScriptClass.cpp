typedef int s32;

extern s32 D_00618BE8;

extern "C" void mUnit__registerNatives(s32 arg0);

extern "C" void mUnit__registerScriptClass(void) {
    mUnit__registerNatives(D_00618BE8);
}
