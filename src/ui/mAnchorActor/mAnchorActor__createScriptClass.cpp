typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619440;

extern "C" void mAnchorActor__createScriptClass(void) {
    D_00619440 = adhoc__createClassRecord();
}
