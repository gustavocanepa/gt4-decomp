#include "types.h"
struct runtime__writeWordAt0x1144Layout {
    char pad0[0x1144];
    s32 unk1144;
};

extern "C" void runtime__writeWordAt0x1144(struct runtime__writeWordAt0x1144Layout *object, s32 value) {
    object->unk1144 = value;
}
