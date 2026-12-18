#include "types.h"
struct runtime__readWordAt0x50_00602D18Layout {
    char pad0[0x50];
    s32 unk50;
};

extern "C" s32 runtime__readWordAt0x50_00602D18(struct runtime__readWordAt0x50_00602D18Layout *object) {
    return object->unk50;
}
