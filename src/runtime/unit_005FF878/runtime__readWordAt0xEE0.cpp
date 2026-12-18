#include "types.h"
struct runtime__readWordAt0xEE0Layout {
    char pad0[0xEE0];
    s32 unkEE0;
};

extern "C" s32 runtime__readWordAt0xEE0(struct runtime__readWordAt0xEE0Layout *object) {
    return object->unkEE0;
}
