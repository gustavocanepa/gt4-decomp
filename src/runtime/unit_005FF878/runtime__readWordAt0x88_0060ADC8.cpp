#include "types.h"
struct runtime__readWordAt0x88_0060ADC8Layout {
    char pad0[0x88];
    s32 unk88;
};

extern "C" s32 runtime__readWordAt0x88_0060ADC8(struct runtime__readWordAt0x88_0060ADC8Layout *object) {
    return object->unk88;
}
