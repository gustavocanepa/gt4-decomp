#include "types.h"
struct runtime__writeWordAt0x117CLayout {
    char pad0[0x117C];
    s32 unk117C;
};

extern "C" void runtime__writeWordAt0x117C(struct runtime__writeWordAt0x117CLayout *object, s32 value) {
    object->unk117C = value;
}
