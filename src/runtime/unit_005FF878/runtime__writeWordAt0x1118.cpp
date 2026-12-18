#include "types.h"
struct runtime__writeWordAt0x1118Layout {
    char pad0[0x1118];
    s32 unk1118;
};

extern "C" void runtime__writeWordAt0x1118(struct runtime__writeWordAt0x1118Layout *object, s32 value) {
    object->unk1118 = value;
}
