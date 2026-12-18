typedef int s32;

extern s32 D_006193F8;

extern "C" void mNetConfPS2__registerNatives(s32 arg0);

extern "C" void mNetConfPS2__registerScriptClass(void) {
    mNetConfPS2__registerNatives(D_006193F8);
}
