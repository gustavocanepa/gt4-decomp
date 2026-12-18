typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_001A6F60__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_001A6F60__destroy(void) {
    adhocStatics_001A6F60__dispatch(0, 0xFFFF);
}
