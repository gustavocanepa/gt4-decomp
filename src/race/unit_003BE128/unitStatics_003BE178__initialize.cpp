typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_003BE178__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003BE178__initialize(void) {
    unitStatics_003BE178__dispatch(1, 0xFFFF);
}
