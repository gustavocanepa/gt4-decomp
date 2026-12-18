typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_0048EEF8__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_0048EEF8__destroy(void) {
    unitStatics_0048EEF8__dispatch(0, 0xFFFF);
}
