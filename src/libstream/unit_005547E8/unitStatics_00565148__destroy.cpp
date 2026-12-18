typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00565148__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00565148__destroy(void) {
    unitStatics_00565148__dispatch(0, 0xFFFF);
}
