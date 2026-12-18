#include "types.h"
struct runtime__writeHalfwordAt0xA6Layout {
    char pad0[0xA6];
    s16 unkA6;
};

extern "C" void runtime__writeHalfwordAt0xA6(struct runtime__writeHalfwordAt0xA6Layout *object, s16 value) {
    object->unkA6 = value;
}
