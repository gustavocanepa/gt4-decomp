#include "types.h"
#include "gt4/mImagePS2.h"
void *memcpy(void *, const void *, unsigned int);

s32 mImagePS2__isNonzeroAt0x14(struct mImagePS2 *arg0) {
    return arg0->unk14 != 0;
}
