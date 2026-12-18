#include "types.h"
struct runtime__readWordAt0x2880_005FADF0Layout {
    char pad0[0x2880];
    s32 unk2880;
};

extern "C" s32 runtime__readWordAt0x2880_005FADF0(struct runtime__readWordAt0x2880_005FADF0Layout *object) {
    return object->unk2880;
}
