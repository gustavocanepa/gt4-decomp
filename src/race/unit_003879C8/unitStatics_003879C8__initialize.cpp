typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_003879C8__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003879C8__initialize(void) {
    unitStatics_003879C8__dispatch(1, 0xFFFF);
}
