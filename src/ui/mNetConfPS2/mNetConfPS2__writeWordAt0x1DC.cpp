#include "types.h"
#include "gt4/mNetConfPS2.h"
extern "C" void mNetConfPS2__writeWordAt0x1DC(struct mNetConfPS2 *object, s32 value) {
    object->unk1DC = value;
}
