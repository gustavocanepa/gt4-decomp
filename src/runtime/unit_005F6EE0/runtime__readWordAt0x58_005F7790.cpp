#include "types.h"
struct runtime__readWordAt0x58_005F7790Layout {
    char pad0[0x58];
    s32 unk58;
};

extern "C" s32 runtime__readWordAt0x58_005F7790(struct runtime__readWordAt0x58_005F7790Layout *object) {
    return object->unk58;
}
