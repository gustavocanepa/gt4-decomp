typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_002BFC18__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_002BFC18__destroy(void) {
    adhocStatics_002BFC18__dispatch(0, 0xFFFF);
}
