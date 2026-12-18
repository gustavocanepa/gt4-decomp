typedef int s32;

extern s32 D_006194B8;

extern "C" void mButtonActor__registerNatives(s32 arg0);

extern "C" void mButtonActor__registerScriptClass(void) {
    mButtonActor__registerNatives(D_006194B8);
}
