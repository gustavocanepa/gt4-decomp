typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_003DEC50__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003DEC50__initialize(void) {
    unitStatics_003DEC50__dispatch(1, 0xFFFF);
}
