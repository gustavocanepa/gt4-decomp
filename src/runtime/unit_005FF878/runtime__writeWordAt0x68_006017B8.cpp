#include "types.h"
struct runtime__writeWordAt0x68_006017B8Layout {
    char pad0[0x68];
    s32 unk68;
};

extern "C" void runtime__writeWordAt0x68_006017B8(struct runtime__writeWordAt0x68_006017B8Layout *object, s32 value) {
    object->unk68 = value;
}
