#include "types.h"
struct runtime__writeWordAt0x1664Layout {
    char pad0[0x1664];
    s32 unk1664;
};

extern "C" void runtime__writeWordAt0x1664(struct runtime__writeWordAt0x1664Layout *object, s32 value) {
    object->unk1664 = value;
}
