#include "types.h"
struct runtime__writeWordAt0x10D0Layout {
    char pad0[0x10D0];
    s32 unk10D0;
};

extern "C" void runtime__writeWordAt0x10D0(struct runtime__writeWordAt0x10D0Layout *object, s32 value) {
    object->unk10D0 = value;
}
