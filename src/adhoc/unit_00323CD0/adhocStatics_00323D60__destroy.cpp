typedef int s32;
typedef unsigned int u32;

extern "C" void adhocStatics_00323D60__dispatch(s32 initialize, u32 priority);

extern "C" void adhocStatics_00323D60__destroy(void) {
    adhocStatics_00323D60__dispatch(0, 0xFFFF);
}
