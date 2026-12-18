typedef int s32;

extern s32 D_00618B58;

extern "C" void mRaceData__registerNatives(s32 arg0);

extern "C" void mRaceData__registerScriptClass(void) {
    mRaceData__registerNatives(D_00618B58);
}
