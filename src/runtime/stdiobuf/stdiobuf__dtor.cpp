#include "gt4/stdiobuf.h"
/* libio (GNU iostream library, gcc 2000-10-03 snapshot): stdiobuf::~stdiobuf.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
typedef int s32;

extern void *stdiobuf__vtable;
extern "C" void _IO_do_write(void *, void *, s32);
extern "C" void filebuf__dtor(void *, s32);
extern "C" void func_005C1628(void *);

extern "C" void stdiobuf__dtor(void *self, s32 deleteFlags) {
    ((struct stdiobuf *)self)->unk50 = &stdiobuf__vtable;
    _IO_do_write(self, ((struct stdiobuf *)self)->unk10, ((s32)*(void **)((char *)self + 0x14) - (s32)*(void **)((char *)self + 0x10)));
    filebuf__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_005C1628(self);
    }
}
