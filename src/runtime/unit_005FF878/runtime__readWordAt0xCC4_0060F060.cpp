#include "types.h"
struct runtime__readWordAt0xCC4_0060F060Layout {
    char pad0[0xCC4];
    s32 unkCC4;
};

extern "C" s32 runtime__readWordAt0xCC4_0060F060(struct runtime__readWordAt0xCC4_0060F060Layout *object) {
    return object->unkCC4;
}
