typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_0012C250__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_0012C250__destroy(void) {
    adhocStatics_0012C250__dispatch(0, 0xFFFF);
}
