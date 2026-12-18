#include "types.h"
struct runtime__readWordAt0xCC4_005F66D8Layout {
    char pad0[0xCC4];
    s32 unkCC4;
};

extern "C" s32 runtime__readWordAt0xCC4_005F66D8(struct runtime__readWordAt0xCC4_005F66D8Layout *object) {
    return object->unkCC4;
}
