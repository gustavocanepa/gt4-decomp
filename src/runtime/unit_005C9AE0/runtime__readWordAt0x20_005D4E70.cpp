#include "types.h"
struct runtime__readWordAt0x20_005D4E70Layout {
    char pad0[0x20];
    s32 unk20;
};

extern "C" s32 runtime__readWordAt0x20_005D4E70(struct runtime__readWordAt0x20_005D4E70Layout *object) {
    return object->unk20;
}
