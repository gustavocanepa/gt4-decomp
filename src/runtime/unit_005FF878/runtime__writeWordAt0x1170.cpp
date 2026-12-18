#include "types.h"
struct runtime__writeWordAt0x1170Layout {
    char pad0[0x1170];
    s32 unk1170;
};

extern "C" void runtime__writeWordAt0x1170(struct runtime__writeWordAt0x1170Layout *object, s32 value) {
    object->unk1170 = value;
}
