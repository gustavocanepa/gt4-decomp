#include "types.h"
struct runtime__readWordAt0xE0_005EA9D0Layout {
    char pad0[0xE0];
    s32 unkE0;
};

extern "C" s32 runtime__readWordAt0xE0_005EA9D0(struct runtime__readWordAt0xE0_005EA9D0Layout *object) {
    return object->unkE0;
}
