typedef int s32;

extern s32 D_00619440;

extern "C" void mAnchorActor__registerNatives(s32 arg0);

extern "C" void mAnchorActor__registerScriptClass(void) {
    mAnchorActor__registerNatives(D_00619440);
}
