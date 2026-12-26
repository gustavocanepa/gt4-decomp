#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

int func_00576FE8(const char *, const char *, const char *, int, int, int, int, void *); /* extern */
s32 func_00577478(s32);                             /* extern */

void func_00576F00(const char *arg0, const char *arg1, const char *arg2, s32 arg3) {
    func_00576FE8(arg0, arg1, arg2, 0, 0, func_00577478(arg3), arg3, 0);
}
