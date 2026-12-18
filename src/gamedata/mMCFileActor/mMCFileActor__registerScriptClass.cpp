typedef int s32;

extern s32 D_006189B8;

extern "C" void mMCFileActor__registerNatives(s32 arg0);

extern "C" void mMCFileActor__registerScriptClass(void) {
    mMCFileActor__registerNatives(D_006189B8);
}
