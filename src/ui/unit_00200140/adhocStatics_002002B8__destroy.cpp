typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002002B8__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002002B8__destroy(void) {
    adhocStatics_002002B8__dispatch(0, 0xFFFF);
}
