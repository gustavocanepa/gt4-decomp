#include "types.h"
struct runtime__readS8At0x89Layout {
    char pad0[0x89];
    s8 unk89;
};

extern "C" s8 runtime__readS8At0x89(struct runtime__readS8At0x89Layout *object) {
    return object->unk89;
}
