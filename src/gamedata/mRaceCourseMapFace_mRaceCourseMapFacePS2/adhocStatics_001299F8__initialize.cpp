typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_001299F8__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_001299F8__initialize(void) {
    adhocStatics_001299F8__dispatch(1, 0xFFFF);
}
