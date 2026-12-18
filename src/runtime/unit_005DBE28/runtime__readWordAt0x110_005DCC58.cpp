#include "types.h"
struct runtime__readWordAt0x110_005DCC58Layout {
    char pad0[0x110];
    s32 unk110;
};

extern "C" s32 runtime__readWordAt0x110_005DCC58(struct runtime__readWordAt0x110_005DCC58Layout *object) {
    return object->unk110;
}
