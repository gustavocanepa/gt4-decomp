typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618F28;

extern "C" void mActor__createScriptClass(void) {
    D_00618F28 = adhoc__createClassRecord();
}
