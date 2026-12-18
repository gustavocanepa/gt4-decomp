#include "types.h"
struct runtime__readDoublewordAt0x70Layout {
    char pad0[0x70];
    s64 unk70;
};

extern "C" s64 runtime__readDoublewordAt0x70(struct runtime__readDoublewordAt0x70Layout *object) {
    return object->unk70;
}
