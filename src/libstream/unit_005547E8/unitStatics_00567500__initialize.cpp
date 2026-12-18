typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00567500__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00567500__initialize(void) {
    unitStatics_00567500__dispatch(1, 0xFFFF);
}
