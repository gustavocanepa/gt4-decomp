#include "types.h"
struct runtime__writeWordAt0x29CLayout {
    char pad0[0x29C];
    s32 unk29C;
};

extern "C" void runtime__writeWordAt0x29C(struct runtime__writeWordAt0x29CLayout *object, s32 value) {
    object->unk29C = value;
}
