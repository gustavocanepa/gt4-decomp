#include "types.h"
struct runtime__writeHalfwordAt0x34Layout {
    char pad0[0x34];
    s16 unk34;
};

extern "C" void runtime__writeHalfwordAt0x34(struct runtime__writeHalfwordAt0x34Layout *object, s16 value) {
    object->unk34 = value;
}
