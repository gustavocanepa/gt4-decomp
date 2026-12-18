#include "types.h"
struct runtime__writeWordAt0x98_005CA320Layout {
    char pad0[0x98];
    s32 unk98;
};

extern "C" void runtime__writeWordAt0x98_005CA320(struct runtime__writeWordAt0x98_005CA320Layout *object, s32 value) {
    object->unk98 = value;
}
