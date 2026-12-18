#include "types.h"
struct runtime__writeWordAt0x113CLayout {
    char pad0[0x113C];
    s32 unk113C;
};

extern "C" void runtime__writeWordAt0x113C(struct runtime__writeWordAt0x113CLayout *object, s32 value) {
    object->unk113C = value;
}
