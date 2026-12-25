#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

int func_00576E10(const char *, int, int, int, int, void *); /* extern */
s32 func_00577478(s32);                             /* extern */

void func_00576DB8(const char *arg0, s32 arg1, void *arg2) {
    func_00576E10(arg0, 0, 0, func_00577478(arg1), arg1, arg2);
}
