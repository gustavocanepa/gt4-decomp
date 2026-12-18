#include "types.h"
struct runtime__writeWordAt0x15CLayout {
    char pad0[0x15C];
    s32 unk15C;
};

extern "C" void runtime__writeWordAt0x15C(struct runtime__writeWordAt0x15CLayout *object, s32 value) {
    object->unk15C = value;
}
