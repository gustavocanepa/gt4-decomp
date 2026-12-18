#include "types.h"
struct runtime__readU8At0xC24Layout {
    char pad0[0xC24];
    u8 unkC24;
};

extern "C" u8 runtime__readU8At0xC24(struct runtime__readU8At0xC24Layout *object) {
    return object->unkC24;
}
