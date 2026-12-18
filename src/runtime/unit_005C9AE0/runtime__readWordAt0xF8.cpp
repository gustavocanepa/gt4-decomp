#include "types.h"
struct runtime__readWordAt0xF8Layout {
    char pad0[0xF8];
    s32 unkF8;
};

extern "C" s32 runtime__readWordAt0xF8(struct runtime__readWordAt0xF8Layout *object) {
    return object->unkF8;
}
