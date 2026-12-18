#include "types.h"
struct runtime__readWordAt0xD8_005FFE98Layout {
    char pad0[0xD8];
    s32 unkD8;
};

extern "C" s32 runtime__readWordAt0xD8_005FFE98(struct runtime__readWordAt0xD8_005FFE98Layout *object) {
    return object->unkD8;
}
