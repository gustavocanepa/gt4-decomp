#include "types.h"
struct runtime__readWordAt0x14_005FB860Layout {
    char pad0[0x14];
    s32 unk14;
};

extern "C" s32 runtime__readWordAt0x14_005FB860(struct runtime__readWordAt0x14_005FB860Layout *object) {
    return object->unk14;
}
