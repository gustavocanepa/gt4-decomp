typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_006197A0;

extern "C" void mKeyEvent__createScriptClass(void) {
    D_006197A0 = adhoc__createClassRecord();
}
