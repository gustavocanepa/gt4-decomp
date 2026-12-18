#include "types.h"
struct runtime__readU8At0x75Layout {
    char pad0[0x75];
    u8 unk75;
};

extern "C" u8 runtime__readU8At0x75(struct runtime__readU8At0x75Layout *object) {
    return object->unk75;
}
