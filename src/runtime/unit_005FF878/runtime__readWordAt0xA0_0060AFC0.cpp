#include "types.h"
struct runtime__readWordAt0xA0_0060AFC0Layout {
    char pad0[0xA0];
    s32 unkA0;
};

extern "C" s32 runtime__readWordAt0xA0_0060AFC0(struct runtime__readWordAt0xA0_0060AFC0Layout *object) {
    return object->unkA0;
}
