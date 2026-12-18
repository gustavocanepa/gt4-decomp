typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002AE148__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002AE148__initialize(void) {
    adhocStatics_002AE148__dispatch(1, 0xFFFF);
}
