#include "types.h"
struct runtime__writeWordAt0x3440Layout {
    char pad0[0x3440];
    s32 unk3440;
};

extern "C" void runtime__writeWordAt0x3440(struct runtime__writeWordAt0x3440Layout *object, s32 value) {
    object->unk3440 = value;
}
