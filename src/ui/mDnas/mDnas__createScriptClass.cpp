typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_006195D8;

extern "C" void mDnas__createScriptClass(void) {
    D_006195D8 = adhoc__createClassRecord();
}
