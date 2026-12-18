#include "types.h"
struct runtime__writeWordAt0x10BCLayout {
    char pad0[0x10BC];
    s32 unk10BC;
};

extern "C" void runtime__writeWordAt0x10BC(struct runtime__writeWordAt0x10BCLayout *object, s32 value) {
    object->unk10BC = value;
}
