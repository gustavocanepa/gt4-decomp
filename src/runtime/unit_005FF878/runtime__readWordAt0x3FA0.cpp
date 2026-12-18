#include "types.h"
struct runtime__readWordAt0x3FA0Layout {
    char pad0[0x3FA0];
    s32 unk3FA0;
};

extern "C" s32 runtime__readWordAt0x3FA0(struct runtime__readWordAt0x3FA0Layout *object) {
    return object->unk3FA0;
}
