#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 hFunctionObjectHandle__destroy(s32, s32);                /* extern */
s32 func_005C1628(s32 *);                       /* extern */

extern char IfScriptEvent__vtable[];
extern char MEventFilter__vtable[];
void IfScriptEvent__dtor(s32 *self, s32 deleteFlags) {
    *self = (s32)IfScriptEvent__vtable;
    hFunctionObjectHandle__destroy(self + 1, 2);
    *self = (s32)MEventFilter__vtable;
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
