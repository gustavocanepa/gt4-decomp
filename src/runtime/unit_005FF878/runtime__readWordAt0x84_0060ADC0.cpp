#include "types.h"
struct runtime__readWordAt0x84_0060ADC0Layout {
    char pad0[0x84];
    s32 unk84;
};

extern "C" s32 runtime__readWordAt0x84_0060ADC0(struct runtime__readWordAt0x84_0060ADC0Layout *object) {
    return object->unk84;
}
