#include "types.h"
struct runtime__writeWordAt0x1130Layout {
    char pad0[0x1130];
    s32 unk1130;
};

extern "C" void runtime__writeWordAt0x1130(struct runtime__writeWordAt0x1130Layout *object, s32 value) {
    object->unk1130 = value;
}
