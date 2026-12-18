typedef int s32;

extern s32 D_00618958;

extern "C" void mGameStats__registerNatives(s32 arg0);

extern "C" void mGameStats__registerScriptClass(void) {
    mGameStats__registerNatives(D_00618958);
}
