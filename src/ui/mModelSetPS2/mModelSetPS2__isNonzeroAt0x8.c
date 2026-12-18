#include "types.h"
#include "gt4/mModelSetPS2.h"
void *memcpy(void *, const void *, unsigned int);

s32 mModelSetPS2__isNonzeroAt0x8(struct mModelSetPS2 *arg0) {
    return arg0->unk8 != 0;
}
