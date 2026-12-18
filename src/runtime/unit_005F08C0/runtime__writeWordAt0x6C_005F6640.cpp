#include "types.h"
struct runtime__writeWordAt0x6C_005F6640Layout {
    char pad0[0x6C];
    s32 unk6C;
};

extern "C" void runtime__writeWordAt0x6C_005F6640(struct runtime__writeWordAt0x6C_005F6640Layout *object, s32 value) {
    object->unk6C = value;
}
