#include "types.h"
struct runtime__writeWordAt0x343CLayout {
    char pad0[0x343C];
    s32 unk343C;
};

extern "C" void runtime__writeWordAt0x343C(struct runtime__writeWordAt0x343CLayout *object, s32 value) {
    object->unk343C = value;
}
