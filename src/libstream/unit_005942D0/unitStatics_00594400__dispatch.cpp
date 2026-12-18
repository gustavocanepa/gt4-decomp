/* libio (GNU iostream library, gcc 2000-10-03 snapshot): __static_initialization_and_destruction_0 of streambuf.cc.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
typedef int s32;
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
extern "C" void _IO_cleanup(void);

extern "C" void unitStatics_00594400__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF && initialize == 0) _IO_cleanup();
}
