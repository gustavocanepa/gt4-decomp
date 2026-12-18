#include "types.h"
struct runtime__writeWordAt0xD64Layout {
    char pad0[0xD64];
    s32 unkD64;
};

extern "C" void runtime__writeWordAt0xD64(struct runtime__writeWordAt0xD64Layout *object, s32 value) {
    object->unkD64 = value;
}
