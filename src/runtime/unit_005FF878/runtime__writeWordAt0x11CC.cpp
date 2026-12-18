#include "types.h"
struct runtime__writeWordAt0x11CCLayout {
    char pad0[0x11CC];
    s32 unk11CC;
};

extern "C" void runtime__writeWordAt0x11CC(struct runtime__writeWordAt0x11CCLayout *object, s32 value) {
    object->unk11CC = value;
}
