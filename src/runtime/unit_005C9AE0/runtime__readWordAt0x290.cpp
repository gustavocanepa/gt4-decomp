#include "types.h"
struct runtime__readWordAt0x290Layout {
    char pad0[0x290];
    s32 unk290;
};

extern "C" s32 runtime__readWordAt0x290(struct runtime__readWordAt0x290Layout *object) {
    return object->unk290;
}
