typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618DA8;

extern "C" void mDnasInst__createScriptClass(void) {
    D_00618DA8 = adhoc__createClassRecord();
}
