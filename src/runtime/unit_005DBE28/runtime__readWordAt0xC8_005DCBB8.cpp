#include "types.h"
struct runtime__readWordAt0xC8_005DCBB8Layout {
    char pad0[0xC8];
    s32 unkC8;
};

extern "C" s32 runtime__readWordAt0xC8_005DCBB8(struct runtime__readWordAt0xC8_005DCBB8Layout *object) {
    return object->unkC8;
}
