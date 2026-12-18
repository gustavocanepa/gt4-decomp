typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_0020AB78__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_0020AB78__destroy(void) {
    adhocStatics_0020AB78__dispatch(0, 0xFFFF);
}
