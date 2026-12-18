typedef int s32;

extern s32 D_00619410;

extern "C" void mStorageMC__registerNatives(s32 arg0);

extern "C" void mStorageMC__registerScriptClass(void) {
    mStorageMC__registerNatives(D_00619410);
}
