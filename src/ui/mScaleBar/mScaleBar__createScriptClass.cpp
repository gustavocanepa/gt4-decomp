typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619160;

extern "C" void mScaleBar__createScriptClass(void) {
    D_00619160 = adhoc__createClassRecord();
}
