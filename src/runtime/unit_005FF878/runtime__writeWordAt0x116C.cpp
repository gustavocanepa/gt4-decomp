#include "types.h"
struct runtime__writeWordAt0x116CLayout {
    char pad0[0x116C];
    s32 unk116C;
};

extern "C" void runtime__writeWordAt0x116C(struct runtime__writeWordAt0x116CLayout *object, s32 value) {
    object->unk116C = value;
}
