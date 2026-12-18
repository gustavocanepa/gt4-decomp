typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_004EF440__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_004EF440__destroy(void) {
    unitStatics_004EF440__dispatch(0, 0xFFFF);
}
