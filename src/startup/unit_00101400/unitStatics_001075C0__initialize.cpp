typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_001075C0__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_001075C0__initialize(void) {
    unitStatics_001075C0__dispatch(1, 0xFFFF);
}
