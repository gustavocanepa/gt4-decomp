#include "types.h"
struct runtime__readWordAt0x60_005FB888Layout {
    char pad0[0x60];
    s32 unk60;
};

extern "C" s32 runtime__readWordAt0x60_005FB888(struct runtime__readWordAt0x60_005FB888Layout *object) {
    return object->unk60;
}
