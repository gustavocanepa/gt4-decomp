#include "types.h"
struct runtime__writeWordAt0x1104Layout {
    char pad0[0x1104];
    s32 unk1104;
};

extern "C" void runtime__writeWordAt0x1104(struct runtime__writeWordAt0x1104Layout *object, s32 value) {
    object->unk1104 = value;
}
