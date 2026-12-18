#include "types.h"
struct ui__readWordAt0xC0_002B8580Layout {
    char pad0[0xC0];
    s32 unkC0;
};

extern "C" s32 ui__readWordAt0xC0_002B8580(struct ui__readWordAt0xC0_002B8580Layout *object) {
    return object->unkC0;
}
