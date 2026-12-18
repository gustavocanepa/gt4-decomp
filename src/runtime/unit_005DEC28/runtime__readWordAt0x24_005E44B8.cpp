#include "types.h"
struct runtime__readWordAt0x24_005E44B8Layout {
    char pad0[0x24];
    s32 unk24;
};

extern "C" s32 runtime__readWordAt0x24_005E44B8(struct runtime__readWordAt0x24_005E44B8Layout *object) {
    return object->unk24;
}
