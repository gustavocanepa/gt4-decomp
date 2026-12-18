typedef int s32;

extern s32 D_006193E0;

extern "C" void mComm__registerNatives(s32 arg0);

extern "C" void mComm__registerScriptClass(void) {
    mComm__registerNatives(D_006193E0);
}
