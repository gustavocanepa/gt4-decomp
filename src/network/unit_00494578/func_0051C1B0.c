#include "types.h"
void *memcpy(void *, const void *, unsigned int);

s32 func_0051BE28();                                /* extern */
s32 func_0051BE60();                            /* extern */
struct Config;
s32 func_0051CD28(s32 *, struct Config *);                        /* extern */

s32 func_0051C1B0(s32 *arg0, struct Config *arg1) {
    s32 temp_s0;
    s32 var_v0;

    var_v0 = func_0051BE28();
    if (var_v0 == 0) {
        temp_s0 = func_0051CD28(arg0, arg1);
        func_0051BE60();
        var_v0 = temp_s0;
    }
    return var_v0;
}
