#include "types.h"
struct runtime__writeWordAt0x17CLayout {
    char pad0[0x17C];
    s32 unk17C;
};

extern "C" void runtime__writeWordAt0x17C(struct runtime__writeWordAt0x17CLayout *object, s32 value) {
    object->unk17C = value;
}
