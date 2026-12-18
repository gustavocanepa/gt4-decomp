#include "types.h"
struct runtime__writeWordAt0x94_0060B258Layout {
    char pad0[0x94];
    s32 unk94;
};

extern "C" void runtime__writeWordAt0x94_0060B258(struct runtime__writeWordAt0x94_0060B258Layout *object, s32 value) {
    object->unk94 = value;
}
