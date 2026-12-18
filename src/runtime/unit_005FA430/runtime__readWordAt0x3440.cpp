#include "types.h"
struct runtime__readWordAt0x3440Layout {
    char pad0[0x3440];
    s32 unk3440;
};

extern "C" s32 runtime__readWordAt0x3440(struct runtime__readWordAt0x3440Layout *object) {
    return object->unk3440;
}
