#include "types.h"
struct runtime__readWordAt0xA64Layout {
    char pad0[0xA64];
    s32 unkA64;
};

extern "C" s32 runtime__readWordAt0xA64(struct runtime__readWordAt0xA64Layout *object) {
    return object->unkA64;
}
