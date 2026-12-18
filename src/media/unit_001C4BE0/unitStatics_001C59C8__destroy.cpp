typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_001C59C8__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_001C59C8__destroy(void) {
    unitStatics_001C59C8__dispatch(0, 0xFFFF);
}
