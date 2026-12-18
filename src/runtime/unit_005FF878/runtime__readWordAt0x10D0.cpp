#include "types.h"
struct runtime__readWordAt0x10D0Layout {
    char pad0[0x10D0];
    s32 unk10D0;
};

extern "C" s32 runtime__readWordAt0x10D0(struct runtime__readWordAt0x10D0Layout *object) {
    return object->unk10D0;
}
