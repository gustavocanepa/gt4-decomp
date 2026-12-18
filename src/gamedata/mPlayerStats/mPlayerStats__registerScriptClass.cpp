typedef int s32;

extern s32 D_00618B10;

extern "C" void mPlayerStats__registerNatives(s32 arg0);

extern "C" void mPlayerStats__registerScriptClass(void) {
    mPlayerStats__registerNatives(D_00618B10);
}
