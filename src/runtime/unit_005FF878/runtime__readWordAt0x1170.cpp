#include "types.h"
struct runtime__readWordAt0x1170Layout {
    char pad0[0x1170];
    s32 unk1170;
};

extern "C" s32 runtime__readWordAt0x1170(struct runtime__readWordAt0x1170Layout *object) {
    return object->unk1170;
}
