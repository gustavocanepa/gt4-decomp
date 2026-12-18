#include "types.h"
struct runtime__readWordAt0x2A0Layout {
    char pad0[0x2A0];
    s32 unk2A0;
};

extern "C" s32 runtime__readWordAt0x2A0(struct runtime__readWordAt0x2A0Layout *object) {
    return object->unk2A0;
}
