#include "types.h"
struct runtime__readWordAt0x60_0060E868Layout {
    char pad0[0x60];
    s32 unk60;
};

extern "C" s32 runtime__readWordAt0x60_0060E868(struct runtime__readWordAt0x60_0060E868Layout *object) {
    return object->unk60;
}
