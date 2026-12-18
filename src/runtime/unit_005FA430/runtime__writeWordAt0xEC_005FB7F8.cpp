#include "types.h"
struct runtime__writeWordAt0xEC_005FB7F8Layout {
    char pad0[0xEC];
    s32 unkEC;
};

extern "C" void runtime__writeWordAt0xEC_005FB7F8(struct runtime__writeWordAt0xEC_005FB7F8Layout *object, s32 value) {
    object->unkEC = value;
}
