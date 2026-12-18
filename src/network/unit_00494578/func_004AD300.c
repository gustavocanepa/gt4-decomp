/* compiler: ee-gcc2.96-nsa-nosib */
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 acquireLock(void *);                      /* extern */
s32 releaseLock(void *);                      /* extern */
s32 func_0057CB00(s32, void *);                 /* extern */

struct func_004AD300_arg1 {
    char pad0[0x80];
    s32 unk80;
};

void func_004AD300(s32 arg0, void *arg1) {
    void *temp_s2;

    temp_s2 = arg0 + 0x10;
    acquireLock(temp_s2);
    acquireLock(arg1);
    ((struct func_004AD300_arg1 *)arg1)->unk80 = 0;
    func_0057CB00(arg0 + 0x40, arg1 + 0x3C);
    releaseLock(arg1);
    releaseLock(temp_s2);
}
