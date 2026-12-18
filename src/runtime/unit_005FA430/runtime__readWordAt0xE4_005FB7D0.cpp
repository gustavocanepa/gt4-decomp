#include "types.h"
struct runtime__readWordAt0xE4_005FB7D0Layout {
    char pad0[0xE4];
    s32 unkE4;
};

extern "C" s32 runtime__readWordAt0xE4_005FB7D0(struct runtime__readWordAt0xE4_005FB7D0Layout *object) {
    return object->unkE4;
}
