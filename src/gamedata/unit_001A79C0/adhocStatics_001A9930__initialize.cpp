typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_001A9930__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_001A9930__initialize(void) {
    adhocStatics_001A9930__dispatch(1, 0xFFFF);
}
