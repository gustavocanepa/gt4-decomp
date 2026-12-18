#include "types.h"
struct runtime__readWordAt0x40_005F4BB0Layout {
    char pad0[0x40];
    s32 unk40;
};

extern "C" s32 runtime__readWordAt0x40_005F4BB0(struct runtime__readWordAt0x40_005F4BB0Layout *object) {
    return object->unk40;
}
