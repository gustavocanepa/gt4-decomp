typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_006193F8;

extern "C" void mNetConfPS2__createScriptClass(void) {
    D_006193F8 = adhoc__createClassRecord();
}
