typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_003AEB10__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003AEB10__initialize(void) {
    unitStatics_003AEB10__dispatch(1, 0xFFFF);
}
