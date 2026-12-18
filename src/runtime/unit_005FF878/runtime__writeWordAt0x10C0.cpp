#include "types.h"
struct runtime__writeWordAt0x10C0Layout {
    char pad0[0x10C0];
    s32 unk10C0;
};

extern "C" void runtime__writeWordAt0x10C0(struct runtime__writeWordAt0x10C0Layout *object, s32 value) {
    object->unk10C0 = value;
}
