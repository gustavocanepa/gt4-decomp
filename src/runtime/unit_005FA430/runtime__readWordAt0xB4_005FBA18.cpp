#include "types.h"
struct runtime__readWordAt0xB4_005FBA18Layout {
    char pad0[0xB4];
    s32 unkB4;
};

extern "C" s32 runtime__readWordAt0xB4_005FBA18(struct runtime__readWordAt0xB4_005FBA18Layout *object) {
    return object->unkB4;
}
