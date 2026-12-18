#include "types.h"
struct runtime__readS8At0x11Layout {
    char pad0[0x11];
    s8 unk11;
};

extern "C" s8 runtime__readS8At0x11(struct runtime__readS8At0x11Layout *object) {
    return object->unk11;
}
