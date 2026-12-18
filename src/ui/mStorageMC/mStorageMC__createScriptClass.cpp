typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619410;

extern "C" void mStorageMC__createScriptClass(void) {
    D_00619410 = adhoc__createClassRecord();
}
