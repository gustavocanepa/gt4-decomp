#include "types.h"
struct runtime__writeWordAt0x124Layout {
    char pad0[0x124];
    s32 unk124;
};

extern "C" void runtime__writeWordAt0x124(struct runtime__writeWordAt0x124Layout *object, s32 value) {
    object->unk124 = value;
}
