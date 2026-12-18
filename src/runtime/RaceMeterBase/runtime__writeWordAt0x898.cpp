#include "types.h"
struct runtime__writeWordAt0x898Layout {
    char pad0[0x898];
    s32 unk898;
};

extern "C" void runtime__writeWordAt0x898(struct runtime__writeWordAt0x898Layout *object, s32 value) {
    object->unk898 = value;
}
