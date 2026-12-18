typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002E0258__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002E0258__destroy(void) {
    adhocStatics_002E0258__dispatch(0, 0xFFFF);
}
