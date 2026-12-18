#include "types.h"
struct runtime__readWordAt0x1674Layout {
    char pad0[0x1674];
    s32 unk1674;
};

extern "C" s32 runtime__readWordAt0x1674(struct runtime__readWordAt0x1674Layout *object) {
    return object->unk1674;
}
