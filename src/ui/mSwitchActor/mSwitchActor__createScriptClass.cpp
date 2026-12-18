typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619A78;

extern "C" void mSwitchActor__createScriptClass(void) {
    D_00619A78 = adhoc__createClassRecord();
}
