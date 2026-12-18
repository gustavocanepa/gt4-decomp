#include "types.h"
struct runtime__writeHalfwordAt0x20Layout {
    char pad0[0x20];
    s16 unk20;
};

extern "C" void runtime__writeHalfwordAt0x20(struct runtime__writeHalfwordAt0x20Layout *object, s16 value) {
    object->unk20 = value;
}
