#include "types.h"
struct runtime__readWordAt0x1144Layout {
    char pad0[0x1144];
    s32 unk1144;
};

extern "C" s32 runtime__readWordAt0x1144(struct runtime__readWordAt0x1144Layout *object) {
    return object->unk1144;
}
