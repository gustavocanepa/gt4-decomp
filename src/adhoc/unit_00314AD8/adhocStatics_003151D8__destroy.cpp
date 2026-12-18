typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_003151D8__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_003151D8__destroy(void) {
    adhocStatics_003151D8__dispatch(0, 0xFFFF);
}
