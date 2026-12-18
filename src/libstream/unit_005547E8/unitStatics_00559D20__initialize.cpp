typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00559D20__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00559D20__initialize(void) {
    unitStatics_00559D20__dispatch(1, 0xFFFF);
}
