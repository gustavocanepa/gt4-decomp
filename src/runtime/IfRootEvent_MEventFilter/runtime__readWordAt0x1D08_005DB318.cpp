#include "types.h"
struct runtime__readWordAt0x1D08_005DB318Layout {
    char pad0[0x1D08];
    s32 unk1D08;
};

extern "C" s32 runtime__readWordAt0x1D08_005DB318(struct runtime__readWordAt0x1D08_005DB318Layout *object) {
    return object->unk1D08;
}
