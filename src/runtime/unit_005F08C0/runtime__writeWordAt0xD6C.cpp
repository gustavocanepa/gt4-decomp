#include "types.h"
struct runtime__writeWordAt0xD6CLayout {
    char pad0[0xD6C];
    s32 unkD6C;
};

extern "C" void runtime__writeWordAt0xD6C(struct runtime__writeWordAt0xD6CLayout *object, s32 value) {
    object->unkD6C = value;
}
