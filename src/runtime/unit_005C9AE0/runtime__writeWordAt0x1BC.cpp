#include "types.h"
struct runtime__writeWordAt0x1BCLayout {
    char pad0[0x1BC];
    s32 unk1BC;
};

extern "C" void runtime__writeWordAt0x1BC(struct runtime__writeWordAt0x1BCLayout *object, s32 value) {
    object->unk1BC = value;
}
