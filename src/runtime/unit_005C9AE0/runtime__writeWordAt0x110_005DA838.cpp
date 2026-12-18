#include "types.h"
struct runtime__writeWordAt0x110_005DA838Layout {
    char pad0[0x110];
    s32 unk110;
};

extern "C" void runtime__writeWordAt0x110_005DA838(struct runtime__writeWordAt0x110_005DA838Layout *object, s32 value) {
    object->unk110 = value;
}
