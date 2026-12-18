typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_005562E8__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_005562E8__destroy(void) {
    unitStatics_005562E8__dispatch(0, 0xFFFF);
}
