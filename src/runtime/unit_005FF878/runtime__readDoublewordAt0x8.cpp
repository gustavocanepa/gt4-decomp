#include "types.h"
struct runtime__readDoublewordAt0x8Layout {
    char pad0[0x8];
    s64 unk8;
};

extern "C" s64 runtime__readDoublewordAt0x8(struct runtime__readDoublewordAt0x8Layout *object) {
    return object->unk8;
}
