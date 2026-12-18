#include "types.h"
struct runtime__readWordAt0x110_005E7000Layout {
    char pad0[0x110];
    s32 unk110;
};

extern "C" s32 runtime__readWordAt0x110_005E7000(struct runtime__readWordAt0x110_005E7000Layout *object) {
    return object->unk110;
}
