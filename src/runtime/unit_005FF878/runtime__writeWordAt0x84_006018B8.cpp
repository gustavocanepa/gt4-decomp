#include "types.h"
struct runtime__writeWordAt0x84_006018B8Layout {
    char pad0[0x84];
    s32 unk84;
};

extern "C" void runtime__writeWordAt0x84_006018B8(struct runtime__writeWordAt0x84_006018B8Layout *object, s32 value) {
    object->unk84 = value;
}
