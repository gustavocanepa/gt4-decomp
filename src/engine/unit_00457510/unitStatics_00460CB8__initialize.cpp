typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00460CB8__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00460CB8__initialize(void) {
    unitStatics_00460CB8__dispatch(1, 0xFFFF);
}
