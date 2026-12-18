#include "types.h"
struct runtime__writeWordAt0x508Layout {
    char pad0[0x508];
    s32 unk508;
};

extern "C" void runtime__writeWordAt0x508(struct runtime__writeWordAt0x508Layout *object, s32 value) {
    object->unk508 = value;
}
