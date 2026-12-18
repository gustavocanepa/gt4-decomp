typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_004B14D0__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_004B14D0__initialize(void) {
    unitStatics_004B14D0__dispatch(1, 0xFFFF);
}
