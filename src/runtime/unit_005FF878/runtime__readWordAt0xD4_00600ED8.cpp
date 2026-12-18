#include "types.h"
struct runtime__readWordAt0xD4_00600ED8Layout {
    char pad0[0xD4];
    s32 unkD4;
};

extern "C" s32 runtime__readWordAt0xD4_00600ED8(struct runtime__readWordAt0xD4_00600ED8Layout *object) {
    return object->unkD4;
}
