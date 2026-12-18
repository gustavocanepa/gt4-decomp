#include "types.h"
struct runtime__readWordAt0xE0_005EA3F8Layout {
    char pad0[0xE0];
    s32 unkE0;
};

extern "C" s32 runtime__readWordAt0xE0_005EA3F8(struct runtime__readWordAt0xE0_005EA3F8Layout *object) {
    return object->unkE0;
}
