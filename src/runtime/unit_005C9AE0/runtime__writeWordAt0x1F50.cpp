#include "types.h"
struct runtime__writeWordAt0x1F50Layout {
    char pad0[0x1F50];
    s32 unk1F50;
};

extern "C" void runtime__writeWordAt0x1F50(struct runtime__writeWordAt0x1F50Layout *object, s32 value) {
    object->unk1F50 = value;
}
