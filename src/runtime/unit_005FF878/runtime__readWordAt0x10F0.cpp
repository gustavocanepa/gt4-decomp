#include "types.h"
struct runtime__readWordAt0x10F0Layout {
    char pad0[0x10F0];
    s32 unk10F0;
};

extern "C" s32 runtime__readWordAt0x10F0(struct runtime__readWordAt0x10F0Layout *object) {
    return object->unk10F0;
}
