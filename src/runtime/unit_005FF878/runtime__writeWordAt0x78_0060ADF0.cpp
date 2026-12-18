#include "types.h"
struct runtime__writeWordAt0x78_0060ADF0Layout {
    char pad0[0x78];
    s32 unk78;
};

extern "C" void runtime__writeWordAt0x78_0060ADF0(struct runtime__writeWordAt0x78_0060ADF0Layout *object, s32 value) {
    object->unk78 = value;
}
