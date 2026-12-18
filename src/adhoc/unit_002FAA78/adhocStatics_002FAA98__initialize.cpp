typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002FAA98__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002FAA98__initialize(void) {
    adhocStatics_002FAA98__dispatch(1, 0xFFFF);
}
