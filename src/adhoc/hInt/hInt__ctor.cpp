#include "gt4/hInt.h"
typedef int s32;

extern void *hInt__vtable;
extern "C" void *hObject__structor_0(void *);

extern "C" void *hInt__ctor(struct hInt *self, s32 value) {
    void *base = hObject__structor_0(self);
    self->unk4 = &hInt__vtable;
    self->unk10_pvoid = (void *)(value);
    return base;
}
