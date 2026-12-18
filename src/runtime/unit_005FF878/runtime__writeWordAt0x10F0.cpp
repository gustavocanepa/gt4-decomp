#include "types.h"
struct runtime__writeWordAt0x10F0Layout {
    char pad0[0x10F0];
    s32 unk10F0;
};

extern "C" void runtime__writeWordAt0x10F0(struct runtime__writeWordAt0x10F0Layout *object, s32 value) {
    object->unk10F0 = value;
}
