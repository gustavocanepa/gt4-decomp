typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002A05B0__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002A05B0__initialize(void) {
    adhocStatics_002A05B0__dispatch(1, 0xFFFF);
}
