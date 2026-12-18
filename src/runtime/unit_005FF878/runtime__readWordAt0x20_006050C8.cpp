#include "types.h"
struct runtime__readWordAt0x20_006050C8Layout {
    char pad0[0x20];
    s32 unk20;
};

extern "C" s32 runtime__readWordAt0x20_006050C8(struct runtime__readWordAt0x20_006050C8Layout *object) {
    return object->unk20;
}
