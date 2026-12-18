#include "types.h"
struct runtime__readWordAt0xA40Layout {
    char pad0[0xA40];
    s32 unkA40;
};

extern "C" s32 runtime__readWordAt0xA40(struct runtime__readWordAt0xA40Layout *object) {
    return object->unkA40;
}
