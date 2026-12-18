#include "types.h"
struct engine__readWordAt0x108Layout {
    char pad0[0x108];
    s32 unk108;
};

extern "C" s32 engine__readWordAt0x108(struct engine__readWordAt0x108Layout *object) {
    return object->unk108;
}
