typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00461B40__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00461B40__initialize(void) {
    unitStatics_00461B40__dispatch(1, 0xFFFF);
}
