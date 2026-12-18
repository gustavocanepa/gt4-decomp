#include "types.h"
struct runtime__readWordAt0xDD8Layout {
    char pad0[0xDD8];
    s32 unkDD8;
};

extern "C" s32 runtime__readWordAt0xDD8(struct runtime__readWordAt0xDD8Layout *object) {
    return object->unkDD8;
}
