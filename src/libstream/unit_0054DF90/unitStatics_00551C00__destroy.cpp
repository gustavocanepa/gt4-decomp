typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00551C00__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00551C00__destroy(void) {
    unitStatics_00551C00__dispatch(0, 0xFFFF);
}
