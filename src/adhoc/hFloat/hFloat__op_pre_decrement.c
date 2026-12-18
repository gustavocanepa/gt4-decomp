#include "types.h"
#include "gt4/hFloat.h"
void *memcpy(void *, const void *, unsigned int);

s32 RefCounter__retain(s32);                         /* extern */
s32 RefCounter__release(s32);                         /* extern */

void hFloat__op_pre_decrement(struct hFloat *self, s32 *result, s32 *left) {
    s32 newObject;
    s32 oldObject;

    self->value = (f32) (self->value - 1.0f);
    if (result != left) {
        newObject = *left;
        if (newObject != 0) {
            RefCounter__retain(newObject);
        }
        oldObject = *result;
        if (oldObject != 0) {
            RefCounter__release(oldObject);
        }
        *result = newObject;
    }
}
