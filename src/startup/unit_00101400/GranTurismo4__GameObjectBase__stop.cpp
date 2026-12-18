#include "types.h"
#include "gt4/CarIconMaker.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 acquireLock();                            /* extern */
s32 releaseLock(void *);                      /* extern */

void GranTurismo4__GameObjectBase__stop(void *arg0) {
    acquireLock();
    if (((struct CarIconMaker *)arg0)->unk5C != 0) {
        ((struct CarIconMaker *)arg0)->unk60 = 1;
    }
    releaseLock(arg0);
}
