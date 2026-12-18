typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619548;

extern "C" void mChaseActor__createScriptClass(void) {
    D_00619548 = adhoc__createClassRecord();
}
