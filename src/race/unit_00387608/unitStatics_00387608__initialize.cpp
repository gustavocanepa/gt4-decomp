typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00387608__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00387608__initialize(void) {
    unitStatics_00387608__dispatch(1, 0xFFFF);
}
