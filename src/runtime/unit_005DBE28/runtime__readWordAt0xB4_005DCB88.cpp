#include "types.h"
struct runtime__readWordAt0xB4_005DCB88Layout {
    char pad0[0xB4];
    s32 unkB4;
};

extern "C" s32 runtime__readWordAt0xB4_005DCB88(struct runtime__readWordAt0xB4_005DCB88Layout *object) {
    return object->unkB4;
}
