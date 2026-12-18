#include "types.h"
struct runtime__readWordAt0x24_005E4070Layout {
    char pad0[0x24];
    s32 unk24;
};

extern "C" s32 runtime__readWordAt0x24_005E4070(struct runtime__readWordAt0x24_005E4070Layout *object) {
    return object->unk24;
}
