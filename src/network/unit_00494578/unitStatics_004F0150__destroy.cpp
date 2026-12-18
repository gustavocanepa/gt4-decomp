typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_004F0150__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_004F0150__destroy(void) {
    unitStatics_004F0150__dispatch(0, 0xFFFF);
}
