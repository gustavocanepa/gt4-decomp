#include "types.h"
struct runtime__clearWordAt0x1CLayout {
    char pad0[0x1C];
    s32 unk1C;
};

extern "C" void runtime__clearWordAt0x1C(struct runtime__clearWordAt0x1CLayout *object) {
    object->unk1C = 0;
}
