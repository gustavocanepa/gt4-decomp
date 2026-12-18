#include "types.h"
struct runtime__readWordAt0x94_006024D8Layout {
    char pad0[0x94];
    s32 unk94;
};

extern "C" s32 runtime__readWordAt0x94_006024D8(struct runtime__readWordAt0x94_006024D8Layout *object) {
    return object->unk94;
}
