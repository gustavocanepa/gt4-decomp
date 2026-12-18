#include "types.h"
struct runtime__readWordAt0x38_0060AFA8Layout {
    char pad0[0x38];
    s32 unk38;
};

extern "C" s32 runtime__readWordAt0x38_0060AFA8(struct runtime__readWordAt0x38_0060AFA8Layout *object) {
    return object->unk38;
}
