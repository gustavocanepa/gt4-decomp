#include "types.h"
struct runtime__readWordAt0x1150Layout {
    char pad0[0x1150];
    s32 unk1150;
};

extern "C" s32 runtime__readWordAt0x1150(struct runtime__readWordAt0x1150Layout *object) {
    return object->unk1150;
}
