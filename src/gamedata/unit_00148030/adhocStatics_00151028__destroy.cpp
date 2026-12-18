typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_00151028__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_00151028__destroy(void) {
    adhocStatics_00151028__dispatch(0, 0xFFFF);
}
