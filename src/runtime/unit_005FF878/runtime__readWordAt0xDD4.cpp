#include "types.h"
struct runtime__readWordAt0xDD4Layout {
    char pad0[0xDD4];
    s32 unkDD4;
};

extern "C" s32 runtime__readWordAt0xDD4(struct runtime__readWordAt0xDD4Layout *object) {
    return object->unkDD4;
}
