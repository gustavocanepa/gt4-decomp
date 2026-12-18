#include "types.h"
struct runtime__writeWordAt0x80_005FB100Layout {
    char pad0[0x80];
    s32 unk80;
};

extern "C" void runtime__writeWordAt0x80_005FB100(struct runtime__writeWordAt0x80_005FB100Layout *object, s32 value) {
    object->unk80 = value;
}
