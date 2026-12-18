#include "types.h"
struct runtime__readWordAt0xA4_005C4F40Layout {
    char pad0[0xA4];
    s32 unkA4;
};

extern "C" s32 runtime__readWordAt0xA4_005C4F40(struct runtime__readWordAt0xA4_005C4F40Layout *object) {
    return object->unkA4;
}
