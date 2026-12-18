#include "types.h"
struct runtime__readWordAt0xCD0Layout {
    char pad0[0xCD0];
    s32 unkCD0;
};

extern "C" s32 runtime__readWordAt0xCD0(struct runtime__readWordAt0xCD0Layout *object) {
    return object->unkCD0;
}
