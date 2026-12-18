#include "types.h"
struct media__readWordAt0x60Layout {
    char pad0[0x60];
    s32 unk60;
};

extern "C" s32 media__readWordAt0x60(struct media__readWordAt0x60Layout *object) {
    return object->unk60;
}
