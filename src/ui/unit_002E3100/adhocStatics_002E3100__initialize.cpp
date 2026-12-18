typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002E3100__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002E3100__initialize(void) {
    adhocStatics_002E3100__dispatch(1, 0xFFFF);
}
