typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002B9010__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002B9010__initialize(void) {
    adhocStatics_002B9010__dispatch(1, 0xFFFF);
}
