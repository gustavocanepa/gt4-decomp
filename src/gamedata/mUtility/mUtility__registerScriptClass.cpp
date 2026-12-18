typedef int s32;

extern s32 D_00618C00;

extern "C" void mUtility__registerNatives(s32 arg0);

extern "C" void mUtility__registerScriptClass(void) {
    mUtility__registerNatives(D_00618C00);
}
