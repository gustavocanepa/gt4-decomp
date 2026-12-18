#include "types.h"
struct runtime__readWordAt0xE8_005EA538Layout {
    char pad0[0xE8];
    s32 unkE8;
};

extern "C" s32 runtime__readWordAt0xE8_005EA538(struct runtime__readWordAt0xE8_005EA538Layout *object) {
    return object->unkE8;
}
