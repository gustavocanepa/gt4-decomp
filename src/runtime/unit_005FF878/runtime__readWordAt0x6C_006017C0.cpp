#include "types.h"
struct runtime__readWordAt0x6C_006017C0Layout {
    char pad0[0x6C];
    s32 unk6C;
};

extern "C" s32 runtime__readWordAt0x6C_006017C0(struct runtime__readWordAt0x6C_006017C0Layout *object) {
    return object->unk6C;
}
