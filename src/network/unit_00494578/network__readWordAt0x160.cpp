#include "types.h"
struct network__readWordAt0x160Layout {
    char pad0[0x160];
    s32 unk160;
};

extern "C" s32 network__readWordAt0x160(struct network__readWordAt0x160Layout *object) {
    return object->unk160;
}
