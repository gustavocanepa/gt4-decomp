#include "types.h"
struct runtime__writeWordAt0x170Layout {
    char pad0[0x170];
    s32 unk170;
};

extern "C" void runtime__writeWordAt0x170(struct runtime__writeWordAt0x170Layout *object, s32 value) {
    object->unk170 = value;
}
