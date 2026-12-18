/* libio (GNU iostream library, gcc 2000-10-03 snapshot): filebuf::~filebuf.
 * licence: libio (GPLv2 with the libio special exception, see THIRD_PARTY.md) */
#include "types.h"
#include "gt4/filebuf.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);
#include "m2c_macros.h"

s32 streambuf__dtor(void *, s32);             /* extern */
s32 _IO_do_write(void *, s32, s32);                    /* extern */
s32 func_005C1628(void *);                      /* extern */

extern char filebuf__vtable[];
void filebuf__dtor(struct filebuf *self, s32 deleteFlags) {
    s32 temp_a1;

    self->unk50 = (void *)(s32)filebuf__vtable;
    if (self->unk38 >= 0) {
        temp_a1 = self->unk10;
        _IO_do_write(self, temp_a1, self->unk14 - temp_a1);
        if (!(self->unk0 & 0x40)) {
            M2C_FIELD(self->unk50, s32 (**)(void *), 0x84)(self);
        }
    }
    streambuf__dtor(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
