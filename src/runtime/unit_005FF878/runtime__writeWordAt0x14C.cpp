#include "types.h"
struct runtime__writeWordAt0x14CLayout {
    char pad0[0x14C];
    s32 unk14C;
};

extern "C" void runtime__writeWordAt0x14C(struct runtime__writeWordAt0x14CLayout *object, s32 value) {
    object->unk14C = value;
}
