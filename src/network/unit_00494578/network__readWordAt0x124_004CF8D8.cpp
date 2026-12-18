#include "types.h"
struct network__readWordAt0x124_004CF8D8Layout {
    char pad0[0x124];
    s32 unk124;
};

extern "C" s32 network__readWordAt0x124_004CF8D8(struct network__readWordAt0x124_004CF8D8Layout *object) {
    return object->unk124;
}
