#include "types.h"
struct runtime__readWordAt0xFD4Layout {
    char pad0[0xFD4];
    s32 unkFD4;
};

extern "C" s32 runtime__readWordAt0xFD4(struct runtime__readWordAt0xFD4Layout *object) {
    return object->unkFD4;
}
