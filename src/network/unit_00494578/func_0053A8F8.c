#include "types.h"
#include "list_request.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_0053ACD0(TimeStamp *, TimeStamp *);
s32 func_0053ABC0(void *, s32);                     /* extern */

s32 func_0053A8F8(s32 arg0, s32 arg1) {
    s8 sp[0x10];
    s32 var_v0;

    var_v0 = 2;
    if ((arg0 != 0) && (arg1 != 0)) {
        var_v0 = func_0053ACD0((TimeStamp *)arg0, (TimeStamp *)sp);
        if (var_v0 == 0) {
            var_v0 = func_0053ABC0(sp, arg1);
        }
    }
    return var_v0;
}
