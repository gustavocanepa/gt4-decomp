#include "types.h"
struct runtime__readWordAt0xA74Layout {
    char pad0[0xA74];
    s32 unkA74;
};

extern "C" s32 runtime__readWordAt0xA74(struct runtime__readWordAt0xA74Layout *object) {
    return object->unkA74;
}
