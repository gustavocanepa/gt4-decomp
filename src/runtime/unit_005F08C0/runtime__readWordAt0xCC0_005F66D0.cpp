#include "types.h"
struct runtime__readWordAt0xCC0_005F66D0Layout {
    char pad0[0xCC0];
    s32 unkCC0;
};

extern "C" s32 runtime__readWordAt0xCC0_005F66D0(struct runtime__readWordAt0xCC0_005F66D0Layout *object) {
    return object->unkCC0;
}
