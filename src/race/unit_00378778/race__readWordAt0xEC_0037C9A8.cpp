#include "types.h"
struct race__readWordAt0xEC_0037C9A8Layout {
    char pad0[0xEC];
    s32 unkEC;
};

extern "C" s32 race__readWordAt0xEC_0037C9A8(struct race__readWordAt0xEC_0037C9A8Layout *object) {
    return object->unkEC;
}
