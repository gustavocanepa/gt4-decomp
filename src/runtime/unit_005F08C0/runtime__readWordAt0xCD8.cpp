#include "types.h"
struct runtime__readWordAt0xCD8Layout {
    char pad0[0xCD8];
    s32 unkCD8;
};

extern "C" s32 runtime__readWordAt0xCD8(struct runtime__readWordAt0xCD8Layout *object) {
    return object->unkCD8;
}
