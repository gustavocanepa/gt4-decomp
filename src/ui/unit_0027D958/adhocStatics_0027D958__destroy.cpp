typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_0027D958__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_0027D958__destroy(void) {
    adhocStatics_0027D958__dispatch(0, 0xFFFF);
}
