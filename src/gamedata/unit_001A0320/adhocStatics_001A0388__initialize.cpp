typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_001A0388__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_001A0388__initialize(void) {
    adhocStatics_001A0388__dispatch(1, 0xFFFF);
}
