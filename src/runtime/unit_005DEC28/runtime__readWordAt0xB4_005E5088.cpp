#include "types.h"
struct runtime__readWordAt0xB4_005E5088Layout {
    char pad0[0xB4];
    s32 unkB4;
};

extern "C" s32 runtime__readWordAt0xB4_005E5088(struct runtime__readWordAt0xB4_005E5088Layout *object) {
    return object->unkB4;
}
