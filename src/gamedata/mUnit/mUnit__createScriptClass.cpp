typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618BE8;

extern "C" void mUnit__createScriptClass(void) {
    D_00618BE8 = adhoc__createClassRecord();
}
