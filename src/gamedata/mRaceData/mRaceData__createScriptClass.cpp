typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618B58;

extern "C" void mRaceData__createScriptClass(void) {
    D_00618B58 = adhoc__createClassRecord();
}
