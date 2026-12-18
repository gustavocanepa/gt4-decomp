typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_003C8EA0__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_003C8EA0__initialize(void) {
    unitStatics_003C8EA0__dispatch(1, 0xFFFF);
}
