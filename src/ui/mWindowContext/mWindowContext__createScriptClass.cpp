typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619378;

extern "C" void mWindowContext__createScriptClass(void) {
    D_00619378 = adhoc__createClassRecord();
}
