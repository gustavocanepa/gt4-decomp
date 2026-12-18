typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_006198C0;

extern "C" void mMoveActor__createScriptClass(void) {
    D_006198C0 = adhoc__createClassRecord();
}
