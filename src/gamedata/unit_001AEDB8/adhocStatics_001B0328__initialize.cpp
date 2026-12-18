typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_001B0328__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_001B0328__initialize(void) {
    adhocStatics_001B0328__dispatch(1, 0xFFFF);
}
