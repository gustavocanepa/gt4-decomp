#include "types.h"
struct runtime__readWordAt0x7C0Layout {
    char pad0[0x7C0];
    s32 unk7C0;
};

extern "C" s32 runtime__readWordAt0x7C0(struct runtime__readWordAt0x7C0Layout *object) {
    return object->unk7C0;
}
