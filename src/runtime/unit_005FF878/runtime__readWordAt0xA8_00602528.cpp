#include "types.h"
struct runtime__readWordAt0xA8_00602528Layout {
    char pad0[0xA8];
    s32 unkA8;
};

extern "C" s32 runtime__readWordAt0xA8_00602528(struct runtime__readWordAt0xA8_00602528Layout *object) {
    return object->unkA8;
}
