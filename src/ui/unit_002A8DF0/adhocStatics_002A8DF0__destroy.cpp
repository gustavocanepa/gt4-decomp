typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002A8DF0__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002A8DF0__destroy(void) {
    adhocStatics_002A8DF0__dispatch(0, 0xFFFF);
}
