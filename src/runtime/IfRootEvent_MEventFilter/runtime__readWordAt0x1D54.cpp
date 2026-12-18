#include "types.h"
struct runtime__readWordAt0x1D54Layout {
    char pad0[0x1D54];
    s32 unk1D54;
};

extern "C" s32 runtime__readWordAt0x1D54(struct runtime__readWordAt0x1D54Layout *object) {
    return object->unk1D54;
}
