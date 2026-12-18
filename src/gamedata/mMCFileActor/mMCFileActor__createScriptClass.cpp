typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_006189B8;

extern "C" void mMCFileActor__createScriptClass(void) {
    D_006189B8 = adhoc__createClassRecord();
}
