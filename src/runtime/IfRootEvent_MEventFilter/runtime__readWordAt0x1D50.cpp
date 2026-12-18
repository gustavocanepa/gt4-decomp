#include "types.h"
struct runtime__readWordAt0x1D50Layout {
    char pad0[0x1D50];
    s32 unk1D50;
};

extern "C" s32 runtime__readWordAt0x1D50(struct runtime__readWordAt0x1D50Layout *object) {
    return object->unk1D50;
}
