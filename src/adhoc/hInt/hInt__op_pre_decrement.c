#include "types.h"
#include "gt4/hInt.h"
void *memcpy(void *, const void *, unsigned int);

s32 func_003285A8(s32);                         /* extern */
s32 func_003285F8(s32);                         /* extern */

void hInt__op_pre_decrement(struct hInt *self, s32 *result, s32 *left) {
    s32 newObject;
    s32 oldObject;

    self->value = (s32) (self->value - 1);
    if (result != left) {
        newObject = *left;
        if (newObject != 0) {
            func_003285A8(newObject);
        }
        oldObject = *result;
        if (oldObject != 0) {
            func_003285F8(oldObject);
        }
        *result = newObject;
    }
}
