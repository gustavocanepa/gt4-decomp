#include "types.h"
struct network__readWordAt0x188Layout {
    char pad0[0x188];
    s32 unk188;
};

extern "C" s32 network__readWordAt0x188(struct network__readWordAt0x188Layout *object) {
    return object->unk188;
}
