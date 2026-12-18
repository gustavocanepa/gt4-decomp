#include "types.h"
struct runtime__writeByteAt0x54_005F8D90Layout {
    char pad0[0x54];
    s8 unk54;
};

extern "C" void runtime__writeByteAt0x54_005F8D90(struct runtime__writeByteAt0x54_005F8D90Layout *object, s8 value) {
    object->unk54 = value;
}
