#include "types.h"
struct ui__writeWordAt0x5CLayout {
    char pad0[0x5C];
    s32 unk5C;
};

extern "C" void ui__writeWordAt0x5C(struct ui__writeWordAt0x5CLayout *object, s32 value) {
    object->unk5C = value;
}
