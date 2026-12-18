#include "types.h"
struct runtime__writeWordAt0x104_005EA500Layout {
    char pad0[0x104];
    s32 unk104;
};

extern "C" void runtime__writeWordAt0x104_005EA500(struct runtime__writeWordAt0x104_005EA500Layout *object, s32 value) {
    object->unk104 = value;
}
