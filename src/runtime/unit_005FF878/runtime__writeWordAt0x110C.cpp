#include "types.h"
struct runtime__writeWordAt0x110CLayout {
    char pad0[0x110C];
    s32 unk110C;
};

extern "C" void runtime__writeWordAt0x110C(struct runtime__writeWordAt0x110CLayout *object, s32 value) {
    object->unk110C = value;
}
