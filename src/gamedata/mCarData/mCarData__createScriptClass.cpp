typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618848;

extern "C" void mCarData__createScriptClass(void) {
    D_00618848 = adhoc__createClassRecord();
}
