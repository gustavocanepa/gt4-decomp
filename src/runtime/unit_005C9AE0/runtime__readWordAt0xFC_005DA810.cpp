#include "types.h"
struct runtime__readWordAt0xFC_005DA810Layout {
    char pad0[0xFC];
    s32 unkFC;
};

extern "C" s32 runtime__readWordAt0xFC_005DA810(struct runtime__readWordAt0xFC_005DA810Layout *object) {
    return object->unkFC;
}
