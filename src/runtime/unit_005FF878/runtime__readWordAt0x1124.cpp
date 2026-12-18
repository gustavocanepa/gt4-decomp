#include "types.h"
struct runtime__readWordAt0x1124Layout {
    char pad0[0x1124];
    s32 unk1124;
};

extern "C" s32 runtime__readWordAt0x1124(struct runtime__readWordAt0x1124Layout *object) {
    return object->unk1124;
}
