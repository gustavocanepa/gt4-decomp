#include "types.h"
struct runtime__readWordAt0x50_006074F0Layout {
    char pad0[0x50];
    s32 unk50;
};

extern "C" s32 runtime__readWordAt0x50_006074F0(struct runtime__readWordAt0x50_006074F0Layout *object) {
    return object->unk50;
}
