#include "types.h"
struct runtime__readWordAt0xCE0Layout {
    char pad0[0xCE0];
    s32 unkCE0;
};

extern "C" s32 runtime__readWordAt0xCE0(struct runtime__readWordAt0xCE0Layout *object) {
    return object->unkCE0;
}
