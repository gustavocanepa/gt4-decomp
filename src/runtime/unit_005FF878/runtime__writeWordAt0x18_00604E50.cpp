#include "types.h"
struct runtime__writeWordAt0x18_00604E50Layout {
    char pad0[0x18];
    s32 unk18;
};

extern "C" void runtime__writeWordAt0x18_00604E50(struct runtime__writeWordAt0x18_00604E50Layout *object, s32 value) {
    object->unk18 = value;
}
