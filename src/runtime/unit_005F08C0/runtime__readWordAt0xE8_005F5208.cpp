#include "types.h"
struct runtime__readWordAt0xE8_005F5208Layout {
    char pad0[0xE8];
    s32 unkE8;
};

extern "C" s32 runtime__readWordAt0xE8_005F5208(struct runtime__readWordAt0xE8_005F5208Layout *object) {
    return object->unkE8;
}
