typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_006194D0;

extern "C" void mButtonEvent__createScriptClass(void) {
    D_006194D0 = adhoc__createClassRecord();
}
