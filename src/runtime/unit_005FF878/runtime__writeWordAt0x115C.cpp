#include "types.h"
struct runtime__writeWordAt0x115CLayout {
    char pad0[0x115C];
    s32 unk115C;
};

extern "C" void runtime__writeWordAt0x115C(struct runtime__writeWordAt0x115CLayout *object, s32 value) {
    object->unk115C = value;
}
