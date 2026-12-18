#include "types.h"
struct runtime__readWordAt0x2A4Layout {
    char pad0[0x2A4];
    s32 unk2A4;
};

extern "C" s32 runtime__readWordAt0x2A4(struct runtime__readWordAt0x2A4Layout *object) {
    return object->unk2A4;
}
