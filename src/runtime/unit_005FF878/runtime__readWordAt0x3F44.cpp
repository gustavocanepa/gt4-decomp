#include "types.h"
struct runtime__readWordAt0x3F44Layout {
    char pad0[0x3F44];
    s32 unk3F44;
};

extern "C" s32 runtime__readWordAt0x3F44(struct runtime__readWordAt0x3F44Layout *object) {
    return object->unk3F44;
}
