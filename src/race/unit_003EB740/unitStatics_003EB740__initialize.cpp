typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_003EB740__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003EB740__initialize(void) {
    unitStatics_003EB740__dispatch(1, 0xFFFF);
}
