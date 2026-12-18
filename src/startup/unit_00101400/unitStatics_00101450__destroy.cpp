typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00101450__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00101450__destroy(void) {
    unitStatics_00101450__dispatch(0, 0xFFFF);
}
