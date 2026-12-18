typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618C00;

extern "C" void mUtility__createScriptClass(void) {
    D_00618C00 = adhoc__createClassRecord();
}
