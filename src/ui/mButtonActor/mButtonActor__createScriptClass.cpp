typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_006194B8;

extern "C" void mButtonActor__createScriptClass(void) {
    D_006194B8 = adhoc__createClassRecord();
}
