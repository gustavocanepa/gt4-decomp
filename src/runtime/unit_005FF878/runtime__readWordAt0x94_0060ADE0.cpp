#include "types.h"
struct runtime__readWordAt0x94_0060ADE0Layout {
    char pad0[0x94];
    s32 unk94;
};

extern "C" s32 runtime__readWordAt0x94_0060ADE0(struct runtime__readWordAt0x94_0060ADE0Layout *object) {
    return object->unk94;
}
