typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002CAF30__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002CAF30__initialize(void) {
    adhocStatics_002CAF30__dispatch(1, 0xFFFF);
}
