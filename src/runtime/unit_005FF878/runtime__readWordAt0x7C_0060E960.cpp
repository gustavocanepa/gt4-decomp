#include "types.h"
struct runtime__readWordAt0x7C_0060E960Layout {
    char pad0[0x7C];
    s32 unk7C;
};

extern "C" s32 runtime__readWordAt0x7C_0060E960(struct runtime__readWordAt0x7C_0060E960Layout *object) {
    return object->unk7C;
}
