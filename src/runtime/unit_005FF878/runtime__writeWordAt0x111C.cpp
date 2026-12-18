#include "types.h"
struct runtime__writeWordAt0x111CLayout {
    char pad0[0x111C];
    s32 unk111C;
};

extern "C" void runtime__writeWordAt0x111C(struct runtime__writeWordAt0x111CLayout *object, s32 value) {
    object->unk111C = value;
}
