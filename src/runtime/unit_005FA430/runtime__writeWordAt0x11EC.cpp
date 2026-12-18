#include "types.h"
struct runtime__writeWordAt0x11ECLayout {
    char pad0[0x11EC];
    s32 unk11EC;
};

extern "C" void runtime__writeWordAt0x11EC(struct runtime__writeWordAt0x11ECLayout *object, s32 value) {
    object->unk11EC = value;
}
