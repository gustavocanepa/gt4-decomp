#include "types.h"
struct runtime__writeWordAt0x345CLayout {
    char pad0[0x345C];
    s32 unk345C;
};

extern "C" void runtime__writeWordAt0x345C(struct runtime__writeWordAt0x345CLayout *object, s32 value) {
    object->unk345C = value;
}
