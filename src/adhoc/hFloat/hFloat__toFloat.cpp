#include "types.h"
#include "gt4/hFloat.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

f32 hFloat__toFloat(void *self) {
    return ((struct hFloat *)self)->value;
}
