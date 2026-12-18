#include "types.h"
struct runtime__readWordAt0xC8_005E7810Layout {
    char pad0[0xC8];
    s32 unkC8;
};

extern "C" s32 runtime__readWordAt0xC8_005E7810(struct runtime__readWordAt0xC8_005E7810Layout *object) {
    return object->unkC8;
}
