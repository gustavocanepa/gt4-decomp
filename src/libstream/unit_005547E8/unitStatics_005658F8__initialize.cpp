typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_005658F8__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_005658F8__initialize(void) {
    unitStatics_005658F8__dispatch(1, 0xFFFF);
}
