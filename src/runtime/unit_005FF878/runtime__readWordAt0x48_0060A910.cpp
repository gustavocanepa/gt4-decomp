#include "types.h"
struct runtime__readWordAt0x48_0060A910Layout {
    char pad0[0x48];
    s32 unk48;
};

extern "C" s32 runtime__readWordAt0x48_0060A910(struct runtime__readWordAt0x48_0060A910Layout *object) {
    return object->unk48;
}
