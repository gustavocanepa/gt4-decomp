typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619878;

extern "C" void mMagnifyActor__createScriptClass(void) {
    D_00619878 = adhoc__createClassRecord();
}
