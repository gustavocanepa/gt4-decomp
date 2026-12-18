#include "types.h"
struct runtime__writeWordAt0x1168Layout {
    char pad0[0x1168];
    s32 unk1168;
};

extern "C" void runtime__writeWordAt0x1168(struct runtime__writeWordAt0x1168Layout *object, s32 value) {
    object->unk1168 = value;
}
