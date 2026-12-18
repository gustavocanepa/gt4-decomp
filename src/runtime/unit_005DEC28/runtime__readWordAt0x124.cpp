#include "types.h"
struct runtime__readWordAt0x124Layout {
    char pad0[0x124];
    s32 unk124;
};

extern "C" s32 runtime__readWordAt0x124(struct runtime__readWordAt0x124Layout *object) {
    return object->unk124;
}
