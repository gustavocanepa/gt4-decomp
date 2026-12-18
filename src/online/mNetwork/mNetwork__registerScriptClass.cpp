typedef int s32;

extern s32 D_00618DC0;

extern "C" void mNetwork__registerNatives(s32 arg0);

extern "C" void mNetwork__registerScriptClass(void) {
    mNetwork__registerNatives(D_00618DC0);
}
