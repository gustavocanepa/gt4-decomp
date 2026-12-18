typedef int s32;

extern s32 D_006198F0;

extern "C" void mOptionMenu__registerNatives(s32 arg0);

extern "C" void mOptionMenu__registerScriptClass(void) {
    mOptionMenu__registerNatives(D_006198F0);
}
