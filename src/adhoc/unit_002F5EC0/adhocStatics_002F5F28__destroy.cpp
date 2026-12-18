typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002F5F28__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002F5F28__destroy(void) {
    adhocStatics_002F5F28__dispatch(0, 0xFFFF);
}
