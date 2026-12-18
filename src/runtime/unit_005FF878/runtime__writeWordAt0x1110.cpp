#include "types.h"
struct runtime__writeWordAt0x1110Layout {
    char pad0[0x1110];
    s32 unk1110;
};

extern "C" void runtime__writeWordAt0x1110(struct runtime__writeWordAt0x1110Layout *object, s32 value) {
    object->unk1110 = value;
}
