typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_004B0890__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_004B0890__destroy(void) {
    unitStatics_004B0890__dispatch(0, 0xFFFF);
}
