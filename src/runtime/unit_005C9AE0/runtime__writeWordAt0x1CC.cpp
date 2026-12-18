#include "types.h"
struct runtime__writeWordAt0x1CCLayout {
    char pad0[0x1CC];
    s32 unk1CC;
};

extern "C" void runtime__writeWordAt0x1CC(struct runtime__writeWordAt0x1CCLayout *object, s32 value) {
    object->unk1CC = value;
}
