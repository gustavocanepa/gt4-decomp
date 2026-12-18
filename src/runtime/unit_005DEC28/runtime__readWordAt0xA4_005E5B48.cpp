#include "types.h"
struct runtime__readWordAt0xA4_005E5B48Layout {
    char pad0[0xA4];
    s32 unkA4;
};

extern "C" s32 runtime__readWordAt0xA4_005E5B48(struct runtime__readWordAt0xA4_005E5B48Layout *object) {
    return object->unkA4;
}
