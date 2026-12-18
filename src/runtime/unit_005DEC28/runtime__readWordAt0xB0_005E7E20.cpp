#include "types.h"
struct runtime__readWordAt0xB0_005E7E20Layout {
    char pad0[0xB0];
    s32 unkB0;
};

extern "C" s32 runtime__readWordAt0xB0_005E7E20(struct runtime__readWordAt0xB0_005E7E20Layout *object) {
    return object->unkB0;
}
