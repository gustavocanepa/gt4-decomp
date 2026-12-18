#include "types.h"
struct runtime__readWordAt0x1118Layout {
    char pad0[0x1118];
    s32 unk1118;
};

extern "C" s32 runtime__readWordAt0x1118(struct runtime__readWordAt0x1118Layout *object) {
    return object->unk1118;
}
