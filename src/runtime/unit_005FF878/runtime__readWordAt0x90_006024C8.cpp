#include "types.h"
struct runtime__readWordAt0x90_006024C8Layout {
    char pad0[0x90];
    s32 unk90;
};

extern "C" s32 runtime__readWordAt0x90_006024C8(struct runtime__readWordAt0x90_006024C8Layout *object) {
    return object->unk90;
}
