#include "types.h"
struct runtime__readWordAt0x1168Layout {
    char pad0[0x1168];
    s32 unk1168;
};

extern "C" s32 runtime__readWordAt0x1168(struct runtime__readWordAt0x1168Layout *object) {
    return object->unk1168;
}
