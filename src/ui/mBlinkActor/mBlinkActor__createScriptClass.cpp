typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619458;

extern "C" void mBlinkActor__createScriptClass(void) {
    D_00619458 = adhoc__createClassRecord();
}
