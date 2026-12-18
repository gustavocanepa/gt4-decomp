typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618FD0;

extern "C" void mFadeActor__createScriptClass(void) {
    D_00618FD0 = adhoc__createClassRecord();
}
