/* libio (GNU iostream library, gcc 2000-10-03 snapshot): an ioassign.cc / iostream inline member?.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_005975B8__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_005975B8__initialize(void) {
    unitStatics_005975B8__dispatch(1, 0xFFFF);
}
