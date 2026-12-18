#include "types.h"
struct runtime__readWordAt0xE4_005DD6C0Layout {
    char pad0[0xE4];
    s32 unkE4;
};

extern "C" s32 runtime__readWordAt0xE4_005DD6C0(struct runtime__readWordAt0xE4_005DD6C0Layout *object) {
    return object->unkE4;
}
