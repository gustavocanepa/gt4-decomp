typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00548950__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00548950__initialize(void) {
    unitStatics_00548950__dispatch(1, 0xFFFF);
}
