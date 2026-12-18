#include "types.h"
struct runtime__readWordAt0x1138Layout {
    char pad0[0x1138];
    s32 unk1138;
};

extern "C" s32 runtime__readWordAt0x1138(struct runtime__readWordAt0x1138Layout *object) {
    return object->unk1138;
}
