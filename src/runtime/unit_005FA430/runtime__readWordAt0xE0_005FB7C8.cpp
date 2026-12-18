#include "types.h"
struct runtime__readWordAt0xE0_005FB7C8Layout {
    char pad0[0xE0];
    s32 unkE0;
};

extern "C" s32 runtime__readWordAt0xE0_005FB7C8(struct runtime__readWordAt0xE0_005FB7C8Layout *object) {
    return object->unkE0;
}
