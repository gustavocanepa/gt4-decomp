#include "types.h"
struct runtime__readWordAt0x74_005F66C8Layout {
    char pad0[0x74];
    s32 unk74;
};

extern "C" s32 runtime__readWordAt0x74_005F66C8(struct runtime__readWordAt0x74_005F66C8Layout *object) {
    return object->unk74;
}
