#include "types.h"
struct runtime__readWordAt0xA60Layout {
    char pad0[0xA60];
    s32 unkA60;
};

extern "C" s32 runtime__readWordAt0xA60(struct runtime__readWordAt0xA60Layout *object) {
    return object->unkA60;
}
