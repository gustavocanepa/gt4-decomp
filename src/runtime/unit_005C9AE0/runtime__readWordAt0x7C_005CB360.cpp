#include "types.h"
struct runtime__readWordAt0x7C_005CB360Layout {
    char pad0[0x7C];
    s32 unk7C;
};

extern "C" s32 runtime__readWordAt0x7C_005CB360(struct runtime__readWordAt0x7C_005CB360Layout *object) {
    return object->unk7C;
}
