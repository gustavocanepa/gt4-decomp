#include "types.h"
struct runtime__readWordAt0x38_0060F860Layout {
    char pad0[0x38];
    s32 unk38;
};

extern "C" s32 runtime__readWordAt0x38_0060F860(struct runtime__readWordAt0x38_0060F860Layout *object) {
    return object->unk38;
}
