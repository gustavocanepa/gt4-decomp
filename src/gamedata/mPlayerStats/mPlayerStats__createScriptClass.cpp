typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618B10;

extern "C" void mPlayerStats__createScriptClass(void) {
    D_00618B10 = adhoc__createClassRecord();
}
