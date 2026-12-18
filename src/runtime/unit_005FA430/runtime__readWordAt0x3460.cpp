#include "types.h"
struct runtime__readWordAt0x3460Layout {
    char pad0[0x3460];
    s32 unk3460;
};

extern "C" s32 runtime__readWordAt0x3460(struct runtime__readWordAt0x3460Layout *object) {
    return object->unk3460;
}
