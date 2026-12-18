#include "types.h"
struct runtime__writeWordAt0x8DCLayout {
    char pad0[0x8DC];
    s32 unk8DC;
};

extern "C" void runtime__writeWordAt0x8DC(struct runtime__writeWordAt0x8DCLayout *object, s32 value) {
    object->unk8DC = value;
}
