#include "types.h"
struct engine__readWordAt0x114Layout {
    char pad0[0x114];
    s32 unk114;
};

extern "C" s32 engine__readWordAt0x114(struct engine__readWordAt0x114Layout *object) {
    return object->unk114;
}
