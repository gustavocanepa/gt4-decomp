typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_00111F40__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_00111F40__destroy(void) {
    adhocStatics_00111F40__dispatch(0, 0xFFFF);
}
