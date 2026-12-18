#include "types.h"
struct ui__readWordAt0x18_0021A7B8Layout {
    char pad0[0x18];
    s32 unk18;
};

extern "C" s32 ui__readWordAt0x18_0021A7B8(struct ui__readWordAt0x18_0021A7B8Layout *object) {
    return object->unk18;
}
