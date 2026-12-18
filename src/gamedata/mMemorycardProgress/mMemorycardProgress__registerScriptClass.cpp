typedef int s32;

extern s32 D_00618A20;

extern "C" void mMemorycardProgress__registerNatives(s32 arg0);

extern "C" void mMemorycardProgress__registerScriptClass(void) {
    mMemorycardProgress__registerNatives(D_00618A20);
}
