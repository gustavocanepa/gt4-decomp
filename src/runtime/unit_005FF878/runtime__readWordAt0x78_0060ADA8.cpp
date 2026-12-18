#include "types.h"
struct runtime__readWordAt0x78_0060ADA8Layout {
    char pad0[0x78];
    s32 unk78;
};

extern "C" s32 runtime__readWordAt0x78_0060ADA8(struct runtime__readWordAt0x78_0060ADA8Layout *object) {
    return object->unk78;
}
