#include "types.h"
struct runtime__writeWordAt0x4_00600E50Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" void runtime__writeWordAt0x4_00600E50(struct runtime__writeWordAt0x4_00600E50Layout *object, s32 value) {
    object->unk4 = value;
}
