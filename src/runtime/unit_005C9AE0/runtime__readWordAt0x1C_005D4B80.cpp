#include "types.h"
struct runtime__readWordAt0x1C_005D4B80Layout {
    char pad0[0x1C];
    s32 unk1C;
};

extern "C" s32 runtime__readWordAt0x1C_005D4B80(struct runtime__readWordAt0x1C_005D4B80Layout *object) {
    return object->unk1C;
}
