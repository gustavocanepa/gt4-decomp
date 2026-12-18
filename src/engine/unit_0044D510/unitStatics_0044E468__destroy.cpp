typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_0044E468__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_0044E468__destroy(void) {
    unitStatics_0044E468__dispatch(0, 0xFFFF);
}
