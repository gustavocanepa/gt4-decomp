#include "types.h"
#include "list_request.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_0053AB70(TimeStamp *, unsigned *);                     /* extern */
s32 func_0053AC78(void *);                          /* extern */

s32 func_0053A818(s32 arg0) {
    s8 sp[0x10];
    s32 var_v0;

    var_v0 = 2;
    if (arg0 != 0) {
        var_v0 = func_0053AC78(sp);
        if (var_v0 == 0) {
            var_v0 = func_0053AB70((TimeStamp *)sp, (unsigned *)arg0);
        }
    }
    return var_v0;
}
