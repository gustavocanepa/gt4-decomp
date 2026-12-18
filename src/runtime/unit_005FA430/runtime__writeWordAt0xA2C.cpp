#include "types.h"
struct runtime__writeWordAt0xA2CLayout {
    char pad0[0xA2C];
    s32 unkA2C;
};

extern "C" void runtime__writeWordAt0xA2C(struct runtime__writeWordAt0xA2CLayout *object, s32 value) {
    object->unkA2C = value;
}
