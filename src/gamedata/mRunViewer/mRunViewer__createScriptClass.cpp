typedef int s32;

extern "C" s32 adhoc__createClassRecord(void);
extern s32 D_00618BA0;

extern "C" void mRunViewer__createScriptClass(void) {
    D_00618BA0 = adhoc__createClassRecord();
}
