typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_00232470__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_00232470__destroy(void) {
    adhocStatics_00232470__dispatch(0, 0xFFFF);
}
