#include "types.h"
struct runtime__readWordAt0xCD4Layout {
    char pad0[0xCD4];
    s32 unkCD4;
};

extern "C" s32 runtime__readWordAt0xCD4(struct runtime__readWordAt0xCD4Layout *object) {
    return object->unkCD4;
}
