typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_003A2718__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003A2718__initialize(void) {
    unitStatics_003A2718__dispatch(1, 0xFFFF);
}
