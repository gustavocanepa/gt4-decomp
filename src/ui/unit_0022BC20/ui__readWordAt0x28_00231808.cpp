#include "types.h"
struct ui__readWordAt0x28_00231808Layout {
    char pad0[0x28];
    s32 unk28;
};

extern "C" s32 ui__readWordAt0x28_00231808(struct ui__readWordAt0x28_00231808Layout *object) {
    return object->unk28;
}
