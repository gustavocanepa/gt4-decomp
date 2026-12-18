#include "types.h"
struct race__readWordAt0xE8_00379318Layout {
    char pad0[0xE8];
    s32 unkE8;
};

extern "C" s32 race__readWordAt0xE8_00379318(struct race__readWordAt0xE8_00379318Layout *object) {
    return object->unkE8;
}
