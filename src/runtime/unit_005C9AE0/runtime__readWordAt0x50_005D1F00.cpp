#include "types.h"
struct runtime__readWordAt0x50_005D1F00Layout {
    char pad0[0x50];
    s32 unk50;
};

extern "C" s32 runtime__readWordAt0x50_005D1F00(struct runtime__readWordAt0x50_005D1F00Layout *object) {
    return object->unk50;
}
