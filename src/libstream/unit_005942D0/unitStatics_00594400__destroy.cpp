/* libio (GNU iostream library, gcc 2000-10-03 snapshot): streambuf.cc's static destructor (_GLOBAL_$D$libio__streambuf__un_link).
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
typedef int s32;
typedef unsigned int u32;

extern "C" void unitStatics_00594400__dispatch(s32 initialize, u32 priority);

extern "C" void unitStatics_00594400__destroy(void) {
    unitStatics_00594400__dispatch(0, 0xFFFF);
}
