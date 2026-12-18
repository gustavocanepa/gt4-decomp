typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_00311068__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_00311068__destroy(void) {
    adhocStatics_00311068__dispatch(0, 0xFFFF);
}
