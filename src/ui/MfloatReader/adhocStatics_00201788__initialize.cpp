typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_00201788__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_00201788__initialize(void) {
    adhocStatics_00201788__dispatch(1, 0xFFFF);
}
