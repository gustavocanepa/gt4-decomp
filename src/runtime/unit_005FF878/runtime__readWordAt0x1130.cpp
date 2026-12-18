#include "types.h"
struct runtime__readWordAt0x1130Layout {
    char pad0[0x1130];
    s32 unk1130;
};

extern "C" s32 runtime__readWordAt0x1130(struct runtime__readWordAt0x1130Layout *object) {
    return object->unk1130;
}
