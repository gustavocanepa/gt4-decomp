typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002534C8__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002534C8__initialize(void) {
    adhocStatics_002534C8__dispatch(1, 0xFFFF);
}
