typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002B5678__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002B5678__destroy(void) {
    adhocStatics_002B5678__dispatch(0, 0xFFFF);
}
