#include "types.h"
struct runtime__writeWordAt0x1660Layout {
    char pad0[0x1660];
    s32 unk1660;
};

extern "C" void runtime__writeWordAt0x1660(struct runtime__writeWordAt0x1660Layout *object, s32 value) {
    object->unk1660 = value;
}
