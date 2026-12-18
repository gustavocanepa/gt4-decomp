typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_003018A0__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_003018A0__initialize(void) {
    adhocStatics_003018A0__dispatch(1, 0xFFFF);
}
