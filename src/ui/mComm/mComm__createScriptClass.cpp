typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_006193E0;

extern "C" void mComm__createScriptClass(void) {
    D_006193E0 = adhoc__createClassRecord();
}
