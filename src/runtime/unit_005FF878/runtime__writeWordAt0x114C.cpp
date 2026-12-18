#include "types.h"
struct runtime__writeWordAt0x114CLayout {
    char pad0[0x114C];
    s32 unk114C;
};

extern "C" void runtime__writeWordAt0x114C(struct runtime__writeWordAt0x114CLayout *object, s32 value) {
    object->unk114C = value;
}
