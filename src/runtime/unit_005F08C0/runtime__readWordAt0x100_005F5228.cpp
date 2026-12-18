#include "types.h"
struct runtime__readWordAt0x100_005F5228Layout {
    char pad0[0x100];
    s32 unk100;
};

extern "C" s32 runtime__readWordAt0x100_005F5228(struct runtime__readWordAt0x100_005F5228Layout *object) {
    return object->unk100;
}
