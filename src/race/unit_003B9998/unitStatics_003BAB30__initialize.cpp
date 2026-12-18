typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_003BAB30__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003BAB30__initialize(void) {
    unitStatics_003BAB30__dispatch(1, 0xFFFF);
}
