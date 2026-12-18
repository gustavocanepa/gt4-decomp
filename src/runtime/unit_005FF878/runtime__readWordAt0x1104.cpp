#include "types.h"
struct runtime__readWordAt0x1104Layout {
    char pad0[0x1104];
    s32 unk1104;
};

extern "C" s32 runtime__readWordAt0x1104(struct runtime__readWordAt0x1104Layout *object) {
    return object->unk1104;
}
