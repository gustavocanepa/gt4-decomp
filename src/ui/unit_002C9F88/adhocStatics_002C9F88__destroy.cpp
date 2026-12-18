typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002C9F88__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002C9F88__destroy(void) {
    adhocStatics_002C9F88__dispatch(0, 0xFFFF);
}
