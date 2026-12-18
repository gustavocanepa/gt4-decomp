typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00566BE0__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00566BE0__destroy(void) {
    unitStatics_00566BE0__dispatch(0, 0xFFFF);
}
