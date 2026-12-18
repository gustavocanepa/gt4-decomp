#include "types.h"
struct runtime__writeWordAt0x1114Layout {
    char pad0[0x1114];
    s32 unk1114;
};

extern "C" void runtime__writeWordAt0x1114(struct runtime__writeWordAt0x1114Layout *object, s32 value) {
    object->unk1114 = value;
}
