#include "types.h"
struct runtime__readWordAt0x40_0060EF18Layout {
    char pad0[0x40];
    s32 unk40;
};

extern "C" s32 runtime__readWordAt0x40_0060EF18(struct runtime__readWordAt0x40_0060EF18Layout *object) {
    return object->unk40;
}
