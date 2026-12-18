typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618DC0;

extern "C" void mNetwork__createScriptClass(void) {
    D_00618DC0 = adhoc__createClassRecord();
}
