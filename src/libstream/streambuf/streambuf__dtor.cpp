#include "gt4/streambuf.h"
/* libio (GNU iostream library, gcc 2000-10-03 snapshot): streambuf::~streambuf.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
typedef int s32;

extern void *streambuf__vtable;
extern "C" void _IO_default_finish(void *, s32);
extern "C" void func_005C1628(void *);

extern "C" void streambuf__dtor(struct streambuf *self, s32 deleteFlags) {
    self->unk50 = &streambuf__vtable;
    _IO_default_finish(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_005C1628(self);
    }
}
