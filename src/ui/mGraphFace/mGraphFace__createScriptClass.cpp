typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619728;

extern "C" void mGraphFace__createScriptClass(void) {
    D_00619728 = adhoc__createClassRecord();
}
