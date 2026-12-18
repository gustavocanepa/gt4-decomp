typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002B6720__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002B6720__destroy(void) {
    adhocStatics_002B6720__dispatch(0, 0xFFFF);
}
