#include "types.h"
struct runtime__readWordAt0x9C_0060AD98Layout {
    char pad0[0x9C];
    s32 unk9C;
};

extern "C" s32 runtime__readWordAt0x9C_0060AD98(struct runtime__readWordAt0x9C_0060AD98Layout *object) {
    return object->unk9C;
}
