typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_001BD920__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_001BD920__initialize(void) {
    adhocStatics_001BD920__dispatch(1, 0xFFFF);
}
