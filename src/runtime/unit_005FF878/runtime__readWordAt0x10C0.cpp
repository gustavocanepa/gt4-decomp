#include "types.h"
struct runtime__readWordAt0x10C0Layout {
    char pad0[0x10C0];
    s32 unk10C0;
};

extern "C" s32 runtime__readWordAt0x10C0(struct runtime__readWordAt0x10C0Layout *object) {
    return object->unk10C0;
}
