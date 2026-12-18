typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_006199D0;

extern "C" void mScrollWindow__createScriptClass(void) {
    D_006199D0 = adhoc__createClassRecord();
}
