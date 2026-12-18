#include "types.h"
struct runtime__readWordAt0x168Layout {
    char pad0[0x168];
    s32 unk168;
};

extern "C" s32 runtime__readWordAt0x168(struct runtime__readWordAt0x168Layout *object) {
    return object->unk168;
}
