typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002D4D10__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002D4D10__destroy(void) {
    adhocStatics_002D4D10__dispatch(0, 0xFFFF);
}
