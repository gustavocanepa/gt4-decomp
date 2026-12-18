typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_003509E8__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003509E8__initialize(void) {
    unitStatics_003509E8__dispatch(1, 0xFFFF);
}
