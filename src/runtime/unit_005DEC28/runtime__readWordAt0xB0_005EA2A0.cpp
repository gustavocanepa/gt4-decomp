#include "types.h"
struct runtime__readWordAt0xB0_005EA2A0Layout {
    char pad0[0xB0];
    s32 unkB0;
};

extern "C" s32 runtime__readWordAt0xB0_005EA2A0(struct runtime__readWordAt0xB0_005EA2A0Layout *object) {
    return object->unkB0;
}
