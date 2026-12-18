#include "types.h"
struct race__readS8At0x10_0043C828Layout {
    char pad0[0x10];
    s8 unk10;
};

extern "C" s8 race__readS8At0x10_0043C828(struct race__readS8At0x10_0043C828Layout *object) {
    return object->unk10;
}
