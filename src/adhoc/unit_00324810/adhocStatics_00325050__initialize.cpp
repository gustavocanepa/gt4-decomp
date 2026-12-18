typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_00325050__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_00325050__initialize(void) {
    adhocStatics_00325050__dispatch(1, 0xFFFF);
}
