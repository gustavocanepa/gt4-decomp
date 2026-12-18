#include "types.h"
struct runtime__writeWordAt0x1138Layout {
    char pad0[0x1138];
    s32 unk1138;
};

extern "C" void runtime__writeWordAt0x1138(struct runtime__writeWordAt0x1138Layout *object, s32 value) {
    object->unk1138 = value;
}
