#include "types.h"
struct runtime__readS16At0x8Layout {
    char pad0[0x8];
    s16 unk8;
};

extern "C" s16 runtime__readS16At0x8(struct runtime__readS16At0x8Layout *object) {
    return object->unk8;
}
