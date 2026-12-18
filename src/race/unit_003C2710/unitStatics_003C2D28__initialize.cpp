typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_003C2D28__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003C2D28__initialize(void) {
    unitStatics_003C2D28__dispatch(1, 0xFFFF);
}
