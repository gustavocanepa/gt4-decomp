#include "types.h"
struct runtime__readWordAt0xB8_005E6228Layout {
    char pad0[0xB8];
    s32 unkB8;
};

extern "C" s32 runtime__readWordAt0xB8_005E6228(struct runtime__readWordAt0xB8_005E6228Layout *object) {
    return object->unkB8;
}
