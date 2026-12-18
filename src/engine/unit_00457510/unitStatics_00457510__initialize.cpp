typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00457510__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00457510__initialize(void) {
    unitStatics_00457510__dispatch(1, 0xFFFF);
}
