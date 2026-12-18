#include "types.h"
struct ui__readWordAt0x6D8_00231090Layout {
    char pad0[0x6D8];
    s32 unk6D8;
};

extern "C" s32 ui__readWordAt0x6D8_00231090(struct ui__readWordAt0x6D8_00231090Layout *object) {
    return object->unk6D8;
}
