#include "types.h"
struct runtime__writeWordAt0x112CLayout {
    char pad0[0x112C];
    s32 unk112C;
};

extern "C" void runtime__writeWordAt0x112C(struct runtime__writeWordAt0x112CLayout *object, s32 value) {
    object->unk112C = value;
}
