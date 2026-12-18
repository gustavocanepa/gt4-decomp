#include "types.h"
struct runtime__readWordAt0x3450Layout {
    char pad0[0x3450];
    s32 unk3450;
};

extern "C" s32 runtime__readWordAt0x3450(struct runtime__readWordAt0x3450Layout *object) {
    return object->unk3450;
}
