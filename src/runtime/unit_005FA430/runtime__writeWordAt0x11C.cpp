#include "types.h"
struct runtime__writeWordAt0x11CLayout {
    char pad0[0x11C];
    s32 unk11C;
};

extern "C" void runtime__writeWordAt0x11C(struct runtime__writeWordAt0x11CLayout *object, s32 value) {
    object->unk11C = value;
}
