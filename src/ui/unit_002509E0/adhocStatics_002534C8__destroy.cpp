typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002534C8__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002534C8__destroy(void) {
    adhocStatics_002534C8__dispatch(0, 0xFFFF);
}
