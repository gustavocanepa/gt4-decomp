#include "types.h"
struct runtime__readWordAt0x74_0060A918Layout {
    char pad0[0x74];
    s32 unk74;
};

extern "C" s32 runtime__readWordAt0x74_0060A918(struct runtime__readWordAt0x74_0060A918Layout *object) {
    return object->unk74;
}
