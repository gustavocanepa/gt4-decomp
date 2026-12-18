#include "types.h"
struct runtime__writeWordAt0xD54Layout {
    char pad0[0xD54];
    s32 unkD54;
};

extern "C" void runtime__writeWordAt0xD54(struct runtime__writeWordAt0xD54Layout *object, s32 value) {
    object->unkD54 = value;
}
