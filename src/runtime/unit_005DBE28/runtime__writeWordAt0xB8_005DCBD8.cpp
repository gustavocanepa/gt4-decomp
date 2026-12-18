#include "types.h"
struct runtime__writeWordAt0xB8_005DCBD8Layout {
    char pad0[0xB8];
    s32 unkB8;
};

extern "C" void runtime__writeWordAt0xB8_005DCBD8(struct runtime__writeWordAt0xB8_005DCBD8Layout *object, s32 value) {
    object->unkB8 = value;
}
