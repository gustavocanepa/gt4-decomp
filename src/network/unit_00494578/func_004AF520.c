#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

void acquireLock();                            /* extern */
s32 releaseLock(void *);                      /* extern */

struct func_004AF520_arg0 {
    char pad0[0x98];
    s32 unk98;
};

s32 func_004AF520(struct func_004AF520_arg0 *arg0) {
    s32 temp_s1;

    acquireLock();
    temp_s1 = arg0->unk98;
    arg0->unk98 = 1;
    releaseLock(arg0);
    return temp_s1 ^ 1;
}
