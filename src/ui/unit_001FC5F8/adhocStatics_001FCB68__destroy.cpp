typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_001FCB68__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_001FCB68__destroy(void) {
    adhocStatics_001FCB68__dispatch(0, 0xFFFF);
}
