#include "types.h"
struct runtime__readWordAt0x70_005F6660Layout {
    char pad0[0x70];
    s32 unk70;
};

extern "C" s32 runtime__readWordAt0x70_005F6660(struct runtime__readWordAt0x70_005F6660Layout *object) {
    return object->unk70;
}
