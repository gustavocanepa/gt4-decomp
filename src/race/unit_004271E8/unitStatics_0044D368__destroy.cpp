typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_0044D368__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_0044D368__destroy(void) {
    unitStatics_0044D368__dispatch(0, 0xFFFF);
}
