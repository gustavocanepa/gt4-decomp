typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_004AC808__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_004AC808__initialize(void) {
    unitStatics_004AC808__dispatch(1, 0xFFFF);
}
