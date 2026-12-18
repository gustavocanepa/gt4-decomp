#include "types.h"
struct runtime__readWordAt0xF34Layout {
    char pad0[0xF34];
    s32 unkF34;
};

extern "C" s32 runtime__readWordAt0xF34(struct runtime__readWordAt0xF34Layout *object) {
    return object->unkF34;
}
