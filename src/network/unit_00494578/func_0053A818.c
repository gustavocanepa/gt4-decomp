#include "types.h"
#include "list_request.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_0053AB70(TimeStamp *, unsigned *);                     /* extern */
s32 func_0053AC78(TimeStamp *);                          /* extern */

s32 func_0053A818(unsigned *arg0) {
    TimeStamp sp;
    s32 var_v0;

    var_v0 = 2;
    if (arg0 != 0) {
        var_v0 = func_0053AC78(&sp);
        if (var_v0 == 0) {
            var_v0 = func_0053AB70(&sp, arg0);
        }
    }
    return var_v0;
}
