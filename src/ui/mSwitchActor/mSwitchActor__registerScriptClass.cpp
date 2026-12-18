typedef int s32;

extern s32 D_00619A78;

extern "C" void mSwitchActor__registerNatives(s32 arg0);

extern "C" void mSwitchActor__registerScriptClass(void) {
    mSwitchActor__registerNatives(D_00619A78);
}
