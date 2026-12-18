#include "types.h"
struct runtime__writeWordAt0x130Layout {
    char pad0[0x130];
    s32 unk130;
};

extern "C" void runtime__writeWordAt0x130(struct runtime__writeWordAt0x130Layout *object, s32 value) {
    object->unk130 = value;
}
