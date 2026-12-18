#include "types.h"
#include "gt4/hInt.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 hObject__structor_1();                            /* extern */

extern char hInt__vtable[];
struct IntCopySource {
    u8 pad0[0x10];
    s32 value;
};

s32 hInt__structor_1(struct hInt *self, struct IntCopySource *source) {
    hObject__structor_1();
    self->unk4_s32 = (s32)hInt__vtable;
    self->value = (s32) source->value;
}
