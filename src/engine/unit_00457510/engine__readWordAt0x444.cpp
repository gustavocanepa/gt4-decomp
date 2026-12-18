#include "types.h"
struct engine__readWordAt0x444Layout {
    char pad0[0x444];
    s32 unk444;
};

extern "C" s32 engine__readWordAt0x444(struct engine__readWordAt0x444Layout *object) {
    return object->unk444;
}
