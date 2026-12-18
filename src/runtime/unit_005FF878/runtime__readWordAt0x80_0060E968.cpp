#include "types.h"
struct runtime__readWordAt0x80_0060E968Layout {
    char pad0[0x80];
    s32 unk80;
};

extern "C" s32 runtime__readWordAt0x80_0060E968(struct runtime__readWordAt0x80_0060E968Layout *object) {
    return object->unk80;
}
