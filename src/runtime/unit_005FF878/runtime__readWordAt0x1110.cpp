#include "types.h"
struct runtime__readWordAt0x1110Layout {
    char pad0[0x1110];
    s32 unk1110;
};

extern "C" s32 runtime__readWordAt0x1110(struct runtime__readWordAt0x1110Layout *object) {
    return object->unk1110;
}
