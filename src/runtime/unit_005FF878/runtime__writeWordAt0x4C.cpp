#include "types.h"
struct runtime__writeWordAt0x4CLayout {
    char pad0[0x4C];
    s32 unk4C;
};

extern "C" void runtime__writeWordAt0x4C(struct runtime__writeWordAt0x4CLayout *object, s32 value) {
    object->unk4C = value;
}
