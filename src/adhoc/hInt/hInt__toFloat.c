#include "types.h"
#include "gt4/hInt.h"
void *memcpy(void *, const void *, unsigned int);

f32 hInt__toFloat(struct hInt *self) {
    return (f32) self->value;
}
