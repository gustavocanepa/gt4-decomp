#include "types.h"
struct engine__readWordAt0x104Layout {
    char pad0[0x104];
    s32 unk104;
};

extern "C" s32 engine__readWordAt0x104(struct engine__readWordAt0x104Layout *object) {
    return object->unk104;
}
