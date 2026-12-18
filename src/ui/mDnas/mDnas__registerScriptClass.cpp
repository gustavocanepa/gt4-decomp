typedef int s32;

extern s32 D_006195D8;

extern "C" void mDnas__registerNatives(s32 arg0);

extern "C" void mDnas__registerScriptClass(void) {
    mDnas__registerNatives(D_006195D8);
}
