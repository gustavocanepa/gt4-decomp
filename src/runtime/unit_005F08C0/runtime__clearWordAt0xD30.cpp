#include "types.h"
struct runtime__clearWordAt0xD30Layout {
    char pad0[0xD30];
    s32 unkD30;
};

extern "C" void runtime__clearWordAt0xD30(struct runtime__clearWordAt0xD30Layout *object) {
    object->unkD30 = 0;
}
