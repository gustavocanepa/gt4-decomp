#include "types.h"
struct runtime__writeWordAt0x10_005FB668Layout {
    char pad0[0x10];
    s32 unk10;
};

extern "C" void runtime__writeWordAt0x10_005FB668(struct runtime__writeWordAt0x10_005FB668Layout *object, s32 value) {
    object->unk10 = value;
}
