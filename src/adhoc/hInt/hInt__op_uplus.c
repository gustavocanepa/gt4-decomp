#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_003285A8(s32);                         /* extern */
s32 func_003285F8(s32);                         /* extern */

void hInt__op_uplus(s32 self, s32 *result, s32 *left) {
    s32 newObject;
    s32 oldObject;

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
