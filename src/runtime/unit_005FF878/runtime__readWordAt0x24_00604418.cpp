#include "types.h"
struct runtime__readWordAt0x24_00604418Layout {
    char pad0[0x24];
    s32 unk24;
};

extern "C" s32 runtime__readWordAt0x24_00604418(struct runtime__readWordAt0x24_00604418Layout *object) {
    return object->unk24;
}
