#include "types.h"
struct runtime__readWordAt0x130Layout {
    char pad0[0x130];
    s32 unk130;
};

extern "C" s32 runtime__readWordAt0x130(struct runtime__readWordAt0x130Layout *object) {
    return object->unk130;
}
