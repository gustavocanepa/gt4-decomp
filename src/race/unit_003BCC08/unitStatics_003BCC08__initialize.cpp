typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_003BCC08__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003BCC08__initialize(void) {
    unitStatics_003BCC08__dispatch(1, 0xFFFF);
}
