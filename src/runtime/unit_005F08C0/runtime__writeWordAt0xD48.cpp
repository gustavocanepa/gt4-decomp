#include "types.h"
struct runtime__writeWordAt0xD48Layout {
    char pad0[0xD48];
    s32 unkD48;
};

extern "C" void runtime__writeWordAt0xD48(struct runtime__writeWordAt0xD48Layout *object, s32 value) {
    object->unkD48 = value;
}
