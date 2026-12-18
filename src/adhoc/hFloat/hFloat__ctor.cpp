#include "types.h"

extern char hFloat__vtable[];
extern "C" void *hObject__structor_0(void *);

struct hFloat { s32 m0; char *vtbl; s32 m8, mC; float value; };

extern "C" void *hFloat__ctor(hFloat *self, float value) {
    void *base = hObject__structor_0(self);
    self->vtbl = hFloat__vtable;
    self->value = value;
    return base;
}
