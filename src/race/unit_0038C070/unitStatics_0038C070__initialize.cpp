typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_0038C070__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_0038C070__initialize(void) {
    unitStatics_0038C070__dispatch(1, 0xFFFF);
}
