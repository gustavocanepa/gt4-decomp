typedef int s32;

extern s32 D_00618BA0;

extern "C" void mRunViewer__registerNatives(s32 arg0);

extern "C" void mRunViewer__registerScriptClass(void) {
    mRunViewer__registerNatives(D_00618BA0);
}
