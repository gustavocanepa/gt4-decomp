#include "gt4/hInt.h"

extern "C" void * adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void hInt__op_post_decrement(hInt *self, s32 *result) {
    s32 boxedResult[4];
    s32 newObject;
    adhoc__boxInt(boxedResult, self->value);
    self->value = self->value - 0x1;
    if (result != boxedResult) {
        newObject = boxedResult[0];
        if (newObject != 0) {
            RefCounter__retain(newObject);
        }
        if (*result != 0) {
            RefCounter__release(*result);
        }
        *result = newObject;
    }
    HInt__dtor(boxedResult, 0x2);
}
