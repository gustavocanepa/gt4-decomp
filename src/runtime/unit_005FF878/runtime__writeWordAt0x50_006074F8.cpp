#include "types.h"
struct runtime__writeWordAt0x50_006074F8Layout {
    char pad0[0x50];
    s32 unk50;
};

extern "C" void runtime__writeWordAt0x50_006074F8(struct runtime__writeWordAt0x50_006074F8Layout *object, s32 value) {
    object->unk50 = value;
}
