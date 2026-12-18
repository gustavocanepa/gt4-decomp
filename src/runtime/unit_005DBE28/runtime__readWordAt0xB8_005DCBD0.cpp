#include "types.h"
struct runtime__readWordAt0xB8_005DCBD0Layout {
    char pad0[0xB8];
    s32 unkB8;
};

extern "C" s32 runtime__readWordAt0xB8_005DCBD0(struct runtime__readWordAt0xB8_005DCBD0Layout *object) {
    return object->unkB8;
}
