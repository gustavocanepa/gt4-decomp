#include "types.h"
struct runtime__readWordAt0xE4_005EA530Layout {
    char pad0[0xE4];
    s32 unkE4;
};

extern "C" s32 runtime__readWordAt0xE4_005EA530(struct runtime__readWordAt0xE4_005EA530Layout *object) {
    return object->unkE4;
}
