#include "types.h"
struct runtime__writeWordAt0x10CCLayout {
    char pad0[0x10CC];
    s32 unk10CC;
};

extern "C" void runtime__writeWordAt0x10CC(struct runtime__writeWordAt0x10CCLayout *object, s32 value) {
    object->unk10CC = value;
}
