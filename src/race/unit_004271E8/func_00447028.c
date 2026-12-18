#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 race__clearWordAt0xA8();                            /* extern */
s32 func_00447188(void *, s32);                 /* extern */

extern char D_006882D8[];
struct func_00447028_arg0 {
    char pad0[0xAC];
    s32 unkAC;
};

void func_00447028(struct func_00447028_arg0 *arg0, s32 arg1) {
    arg0->unkAC = (s32)D_006882D8;
    race__clearWordAt0xA8();
    func_00447188(arg0, arg1);
}
