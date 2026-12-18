#include "types.h"
struct runtime__writeWordAt0x344CLayout {
    char pad0[0x344C];
    s32 unk344C;
};

extern "C" void runtime__writeWordAt0x344C(struct runtime__writeWordAt0x344CLayout *object, s32 value) {
    object->unk344C = value;
}
