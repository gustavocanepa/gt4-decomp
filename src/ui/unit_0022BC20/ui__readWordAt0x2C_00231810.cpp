#include "types.h"
struct ui__readWordAt0x2C_00231810Layout {
    char pad0[0x2C];
    s32 unk2C;
};

extern "C" s32 ui__readWordAt0x2C_00231810(struct ui__readWordAt0x2C_00231810Layout *object) {
    return object->unk2C;
}
