#include "types.h"
struct runtime__readWordAt0xCC8Layout {
    char pad0[0xCC8];
    s32 unkCC8;
};

extern "C" s32 runtime__readWordAt0xCC8(struct runtime__readWordAt0xCC8Layout *object) {
    return object->unkCC8;
}
