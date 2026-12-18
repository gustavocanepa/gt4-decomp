#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 hFunctionObjectHandle__destroy(s32, s32);                /* extern */
s32 func_005C1628(s32 *);                       /* extern */

extern char hArrayCompare__vtable[];
extern char FunctionCompare__vtable[];
void FunctionCompare__dtor(s32 *self, s32 deleteFlags) {
    *self = (s32)FunctionCompare__vtable;
    hFunctionObjectHandle__destroy(self + 1, 2);
    *self = (s32)hArrayCompare__vtable;
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
