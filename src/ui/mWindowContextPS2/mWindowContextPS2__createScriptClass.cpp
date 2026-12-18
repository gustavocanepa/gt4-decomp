typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00619390;

extern "C" void mWindowContextPS2__createScriptClass(void) {
    D_00619390 = adhoc__createClassRecord();
}
