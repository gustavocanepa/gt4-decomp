#include "types.h"
struct runtime__writeWordAt0x70_005F6658Layout {
    char pad0[0x70];
    s32 unk70;
};

extern "C" void runtime__writeWordAt0x70_005F6658(struct runtime__writeWordAt0x70_005F6658Layout *object, s32 value) {
    object->unk70 = value;
}
