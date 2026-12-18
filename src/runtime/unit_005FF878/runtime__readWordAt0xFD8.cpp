#include "types.h"
struct runtime__readWordAt0xFD8Layout {
    char pad0[0xFD8];
    s32 unkFD8;
};

extern "C" s32 runtime__readWordAt0xFD8(struct runtime__readWordAt0xFD8Layout *object) {
    return object->unkFD8;
}
