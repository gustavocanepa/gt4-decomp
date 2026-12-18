#include "types.h"
struct runtime__readWordAt0x14_00613C78Layout {
    char pad0[0x14];
    s32 unk14;
};

extern "C" s32 runtime__readWordAt0x14_00613C78(struct runtime__readWordAt0x14_00613C78Layout *object) {
    return object->unk14;
}
