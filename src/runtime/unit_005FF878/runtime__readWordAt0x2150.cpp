#include "types.h"
struct runtime__readWordAt0x2150Layout {
    char pad0[0x2150];
    s32 unk2150;
};

extern "C" s32 runtime__readWordAt0x2150(struct runtime__readWordAt0x2150Layout *object) {
    return object->unk2150;
}
