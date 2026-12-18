typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619A48;

extern "C" void mSliderBar__createScriptClass(void) {
    D_00619A48 = adhoc__createClassRecord();
}
