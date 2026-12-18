typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_003D6208__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003D6208__initialize(void) {
    unitStatics_003D6208__dispatch(1, 0xFFFF);
}
