#include "types.h"
struct runtime__readWordAt0x74_00601810Layout {
    char pad0[0x74];
    s32 unk74;
};

extern "C" s32 runtime__readWordAt0x74_00601810(struct runtime__readWordAt0x74_00601810Layout *object) {
    return object->unk74;
}
