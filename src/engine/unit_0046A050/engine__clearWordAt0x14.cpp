#include "types.h"
struct engine__clearWordAt0x14Layout {
    char pad0[0x14];
    s32 unk14;
};

extern "C" void engine__clearWordAt0x14(struct engine__clearWordAt0x14Layout *object) {
    object->unk14 = 0;
}
