typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00430210__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00430210__initialize(void) {
    unitStatics_00430210__dispatch(1, 0xFFFF);
}
