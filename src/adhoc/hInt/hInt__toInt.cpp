#include "types.h"
#include "gt4/hInt.h"
extern "C" s32 hInt__toInt(struct hInt *self) {
    return self->value;
}
