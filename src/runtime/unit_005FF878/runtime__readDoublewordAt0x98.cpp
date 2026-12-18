#include "types.h"
struct runtime__readDoublewordAt0x98Layout {
    char pad0[0x98];
    s64 unk98;
};

extern "C" s64 runtime__readDoublewordAt0x98(struct runtime__readDoublewordAt0x98Layout *object) {
    return object->unk98;
}
