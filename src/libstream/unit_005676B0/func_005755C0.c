/* compiler: ee-gcc2.96-nsa-nosib */
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 func_00575950(void *);                      /* extern */
s32 func_00575A38(void *);                      /* extern */
s32 func_00575A40(void *);                      /* extern */
s32 acquireLock();                            /* extern */
s32 releaseLock(void *);                      /* extern */

struct func_005755C0_arg0 {
    char pad0[0x50];
    s32 unk50;
};

void func_005755C0(struct func_005755C0_arg0 *arg0) {
    acquireLock();
    if (arg0->unk50 != 0) {
        func_00575950(arg0);
        func_00575A38(arg0);
        func_00575A40(arg0);
    }
    releaseLock(arg0);
}
