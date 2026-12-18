#include "types.h"
struct runtime__readWordAt0x10_0060B220Layout {
    char pad0[0x10];
    s32 unk10;
};

extern "C" s32 runtime__readWordAt0x10_0060B220(struct runtime__readWordAt0x10_0060B220Layout *object) {
    return object->unk10;
}
