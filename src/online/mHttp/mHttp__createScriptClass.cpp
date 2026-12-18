typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618D88;

extern "C" void mHttp__createScriptClass(void) {
    D_00618D88 = adhoc__createClassRecord();
}
