#include "types.h"
struct runtime__readWordAt0x74_0060ADA0Layout {
    char pad0[0x74];
    s32 unk74;
};

extern "C" s32 runtime__readWordAt0x74_0060ADA0(struct runtime__readWordAt0x74_0060ADA0Layout *object) {
    return object->unk74;
}
