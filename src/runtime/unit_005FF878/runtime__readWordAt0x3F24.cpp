#include "types.h"
struct runtime__readWordAt0x3F24Layout {
    char pad0[0x3F24];
    s32 unk3F24;
};

extern "C" s32 runtime__readWordAt0x3F24(struct runtime__readWordAt0x3F24Layout *object) {
    return object->unk3F24;
}
