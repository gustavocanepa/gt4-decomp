typedef int s32;

extern s32 D_00618D88;

extern "C" void mHttp__registerNatives(s32 arg0);

extern "C" void mHttp__registerScriptClass(void) {
    mHttp__registerNatives(D_00618D88);
}
