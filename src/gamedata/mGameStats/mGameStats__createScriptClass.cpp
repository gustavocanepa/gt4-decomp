typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618958;

extern "C" void mGameStats__createScriptClass(void) {
    D_00618958 = adhoc__createClassRecord();
}
