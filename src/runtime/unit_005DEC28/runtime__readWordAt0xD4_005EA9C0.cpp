#include "types.h"
struct runtime__readWordAt0xD4_005EA9C0Layout {
    char pad0[0xD4];
    s32 unkD4;
};

extern "C" s32 runtime__readWordAt0xD4_005EA9C0(struct runtime__readWordAt0xD4_005EA9C0Layout *object) {
    return object->unkD4;
}
