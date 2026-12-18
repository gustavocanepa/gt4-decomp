#include "types.h"
struct runtime__readWordAt0x170Layout {
    char pad0[0x170];
    s32 unk170;
};

extern "C" s32 runtime__readWordAt0x170(struct runtime__readWordAt0x170Layout *object) {
    return object->unk170;
}
