#include "types.h"
struct runtime__readWordAt0x44_0060F890Layout {
    char pad0[0x44];
    s32 unk44;
};

extern "C" s32 runtime__readWordAt0x44_0060F890(struct runtime__readWordAt0x44_0060F890Layout *object) {
    return object->unk44;
}
