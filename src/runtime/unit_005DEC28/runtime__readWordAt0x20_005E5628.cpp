#include "types.h"
struct runtime__readWordAt0x20_005E5628Layout {
    char pad0[0x20];
    s32 unk20;
};

extern "C" s32 runtime__readWordAt0x20_005E5628(struct runtime__readWordAt0x20_005E5628Layout *object) {
    return object->unk20;
}
