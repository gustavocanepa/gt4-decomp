#include "types.h"
struct network__readWordAt0xBA8Layout {
    char pad0[0xBA8];
    s32 unkBA8;
};

extern "C" s32 network__readWordAt0xBA8(struct network__readWordAt0xBA8Layout *object) {
    return object->unkBA8;
}
