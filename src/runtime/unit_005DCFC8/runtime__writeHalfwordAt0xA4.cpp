#include "types.h"
struct runtime__writeHalfwordAt0xA4Layout {
    char pad0[0xA4];
    s16 unkA4;
};

extern "C" void runtime__writeHalfwordAt0xA4(struct runtime__writeHalfwordAt0xA4Layout *object, s16 value) {
    object->unkA4 = value;
}
