#include "types.h"
struct runtime__readWordAt0xD4_005DD740Layout {
    char pad0[0xD4];
    s32 unkD4;
};

extern "C" s32 runtime__readWordAt0xD4_005DD740(struct runtime__readWordAt0xD4_005DD740Layout *object) {
    return object->unkD4;
}
