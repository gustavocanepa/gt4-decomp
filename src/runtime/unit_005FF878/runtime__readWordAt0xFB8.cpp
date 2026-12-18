#include "types.h"
struct runtime__readWordAt0xFB8Layout {
    char pad0[0xFB8];
    s32 unkFB8;
};

extern "C" s32 runtime__readWordAt0xFB8(struct runtime__readWordAt0xFB8Layout *object) {
    return object->unkFB8;
}
