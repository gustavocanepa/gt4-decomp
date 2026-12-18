#include "types.h"
#include "gt4/CarIconMaker.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 acquireLock();                            /* extern */
s32 releaseLock(void *);                      /* extern */

void GranTurismo4__GameObjectPS2__terminate(void *arg0) {
    acquireLock();
    if (((struct CarIconMaker *)arg0)->unk68 == 0) {
        ((struct CarIconMaker *)arg0)->unk68 = 1;
    }
    releaseLock(arg0);
}
