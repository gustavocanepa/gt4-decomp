#include "types.h"
struct runtime__writeWordAt0x10_00600E90Layout {
    char pad0[0x10];
    s32 unk10;
};

extern "C" void runtime__writeWordAt0x10_00600E90(struct runtime__writeWordAt0x10_00600E90Layout *object, s32 value) {
    object->unk10 = value;
}
