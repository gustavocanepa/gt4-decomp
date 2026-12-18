#include "types.h"
struct runtime__readWordAt0x1F50Layout {
    char pad0[0x1F50];
    s32 unk1F50;
};

extern "C" s32 runtime__readWordAt0x1F50(struct runtime__readWordAt0x1F50Layout *object) {
    return object->unk1F50;
}
