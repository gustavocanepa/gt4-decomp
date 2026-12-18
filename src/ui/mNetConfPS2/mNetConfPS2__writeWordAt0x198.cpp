#include "types.h"
#include "gt4/mNetConfPS2.h"
extern "C" void mNetConfPS2__writeWordAt0x198(struct mNetConfPS2 *object, s32 value) {
    object->unk198 = value;
}
