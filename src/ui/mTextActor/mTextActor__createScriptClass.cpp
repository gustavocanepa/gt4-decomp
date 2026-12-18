typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619A90;

extern "C" void mTextActor__createScriptClass(void) {
    D_00619A90 = adhoc__createClassRecord();
}
