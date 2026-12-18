typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002C3E80__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002C3E80__initialize(void) {
    adhocStatics_002C3E80__dispatch(1, 0xFFFF);
}
