typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00562210__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00562210__destroy(void) {
    unitStatics_00562210__dispatch(0, 0xFFFF);
}
