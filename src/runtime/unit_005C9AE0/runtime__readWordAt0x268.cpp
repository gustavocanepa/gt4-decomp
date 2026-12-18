#include "types.h"
struct runtime__readWordAt0x268Layout {
    char pad0[0x268];
    s32 unk268;
};

extern "C" s32 runtime__readWordAt0x268(struct runtime__readWordAt0x268Layout *object) {
    return object->unk268;
}
