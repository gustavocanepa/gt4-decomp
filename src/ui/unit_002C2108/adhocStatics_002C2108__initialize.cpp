typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002C2108__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002C2108__initialize(void) {
    adhocStatics_002C2108__dispatch(1, 0xFFFF);
}
