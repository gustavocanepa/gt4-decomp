typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618A20;

extern "C" void mMemorycardProgress__createScriptClass(void) {
    D_00618A20 = adhoc__createClassRecord();
}
