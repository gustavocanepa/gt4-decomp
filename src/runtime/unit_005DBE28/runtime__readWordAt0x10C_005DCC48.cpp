#include "types.h"
struct runtime__readWordAt0x10C_005DCC48Layout {
    char pad0[0x10C];
    s32 unk10C;
};

extern "C" s32 runtime__readWordAt0x10C_005DCC48(struct runtime__readWordAt0x10C_005DCC48Layout *object) {
    return object->unk10C;
}
