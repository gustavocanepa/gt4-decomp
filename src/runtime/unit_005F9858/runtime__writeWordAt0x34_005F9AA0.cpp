#include "types.h"
struct runtime__writeWordAt0x34_005F9AA0Layout {
    char pad0[0x34];
    s32 unk34;
};

extern "C" void runtime__writeWordAt0x34_005F9AA0(struct runtime__writeWordAt0x34_005F9AA0Layout *object, s32 value) {
    object->unk34 = value;
}
