#include "types.h"
struct adhoc__writeWordAt0x0Layout {
    s32 unk0;
};

extern "C" void adhoc__writeWordAt0x0(struct adhoc__writeWordAt0x0Layout *object, s32 value) {
    object->unk0 = value;
}
