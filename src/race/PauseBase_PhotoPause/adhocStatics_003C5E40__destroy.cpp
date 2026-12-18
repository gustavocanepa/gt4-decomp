typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_003C5E40__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_003C5E40__destroy(void) {
    adhocStatics_003C5E40__dispatch(0, 0xFFFF);
}
