#include "types.h"
struct runtime__writeWordAt0x1ACLayout {
    char pad0[0x1AC];
    s32 unk1AC;
};

extern "C" void runtime__writeWordAt0x1AC(struct runtime__writeWordAt0x1ACLayout *object, s32 value) {
    object->unk1AC = value;
}
