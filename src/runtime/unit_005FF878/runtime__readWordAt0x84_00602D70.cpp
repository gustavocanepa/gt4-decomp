#include "types.h"
struct runtime__readWordAt0x84_00602D70Layout {
    char pad0[0x84];
    s32 unk84;
};

extern "C" s32 runtime__readWordAt0x84_00602D70(struct runtime__readWordAt0x84_00602D70Layout *object) {
    return object->unk84;
}
