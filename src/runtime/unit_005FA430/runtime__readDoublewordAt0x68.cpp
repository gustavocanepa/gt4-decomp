#include "types.h"
struct runtime__readDoublewordAt0x68Layout {
    char pad0[0x68];
    s64 unk68;
};

extern "C" s64 runtime__readDoublewordAt0x68(struct runtime__readDoublewordAt0x68Layout *object) {
    return object->unk68;
}
