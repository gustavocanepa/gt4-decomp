#include "types.h"
struct runtime__writeWordAt0x3458Layout {
    char pad0[0x3458];
    s32 unk3458;
};

extern "C" void runtime__writeWordAt0x3458(struct runtime__writeWordAt0x3458Layout *object, s32 value) {
    object->unk3458 = value;
}
