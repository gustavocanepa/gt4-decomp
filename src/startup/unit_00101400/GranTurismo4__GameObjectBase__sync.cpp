#include "types.h"
#include "gt4/CarIconMaker.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 GranTurismo4__GameObjectBase__stop();                            /* extern */
s32 acquireLock(void *);                      /* extern */
s32 releaseLock(void *);                      /* extern */
s32 func_005767E0(void *);                      /* extern */

void GranTurismo4__GameObjectBase__sync(void *arg0) {
    GranTurismo4__GameObjectBase__stop();
    acquireLock(arg0);
    if (((struct CarIconMaker *)arg0)->unk5C != 0) {
        func_005767E0(arg0);
    }
    releaseLock(arg0);
}
