typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_00303170__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_00303170__initialize(void) {
    adhocStatics_00303170__dispatch(1, 0xFFFF);
}
