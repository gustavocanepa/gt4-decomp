#include "types.h"
struct runtime__writeWordAt0x3450Layout {
    char pad0[0x3450];
    s32 unk3450;
};

extern "C" void runtime__writeWordAt0x3450(struct runtime__writeWordAt0x3450Layout *object, s32 value) {
    object->unk3450 = value;
}
