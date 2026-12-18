#include "types.h"
struct runtime__readWordAt0x3F68Layout {
    char pad0[0x3F68];
    s32 unk3F68;
};

extern "C" s32 runtime__readWordAt0x3F68(struct runtime__readWordAt0x3F68Layout *object) {
    return object->unk3F68;
}
