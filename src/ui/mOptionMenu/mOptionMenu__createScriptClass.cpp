typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_006198F0;

extern "C" void mOptionMenu__createScriptClass(void) {
    D_006198F0 = adhoc__createClassRecord();
}
