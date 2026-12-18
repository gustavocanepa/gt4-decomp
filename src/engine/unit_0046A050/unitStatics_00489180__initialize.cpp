typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00489180__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00489180__initialize(void) {
    unitStatics_00489180__dispatch(1, 0xFFFF);
}
