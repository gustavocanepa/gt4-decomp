#include "types.h"
struct runtime__writeWordAt0xA5CLayout {
    char pad0[0xA5C];
    s32 unkA5C;
};

extern "C" void runtime__writeWordAt0xA5C(struct runtime__writeWordAt0xA5CLayout *object, s32 value) {
    object->unkA5C = value;
}
