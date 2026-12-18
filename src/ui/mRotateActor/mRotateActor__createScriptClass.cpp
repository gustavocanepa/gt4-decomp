typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619940;

extern "C" void mRotateActor__createScriptClass(void) {
    D_00619940 = adhoc__createClassRecord();
}
