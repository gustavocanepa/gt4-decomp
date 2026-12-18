typedef int s32;

extern s32 D_00618DA8;

extern "C" void mDnasInst__registerNatives(s32 arg0);

extern "C" void mDnasInst__registerScriptClass(void) {
    mDnasInst__registerNatives(D_00618DA8);
}
