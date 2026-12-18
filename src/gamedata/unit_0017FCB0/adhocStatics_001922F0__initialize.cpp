typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_001922F0__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_001922F0__initialize(void) {
    adhocStatics_001922F0__dispatch(1, 0xFFFF);
}
