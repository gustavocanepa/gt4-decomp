#include "types.h"
struct runtime__readWordAt0x490Layout {
    char pad0[0x490];
    s32 unk490;
};

extern "C" s32 runtime__readWordAt0x490(struct runtime__readWordAt0x490Layout *object) {
    return object->unk490;
}
