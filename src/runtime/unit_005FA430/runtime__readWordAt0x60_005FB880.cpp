#include "types.h"
struct runtime__readWordAt0x60_005FB880Layout {
    char pad0[0x60];
    s32 unk60;
};

extern "C" s32 runtime__readWordAt0x60_005FB880(struct runtime__readWordAt0x60_005FB880Layout *object) {
    return object->unk60;
}
