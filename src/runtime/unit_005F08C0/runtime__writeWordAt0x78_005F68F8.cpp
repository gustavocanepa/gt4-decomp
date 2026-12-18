#include "types.h"
struct runtime__writeWordAt0x78_005F68F8Layout {
    char pad0[0x78];
    s32 unk78;
};

extern "C" void runtime__writeWordAt0x78_005F68F8(struct runtime__writeWordAt0x78_005F68F8Layout *object, s32 value) {
    object->unk78 = value;
}
