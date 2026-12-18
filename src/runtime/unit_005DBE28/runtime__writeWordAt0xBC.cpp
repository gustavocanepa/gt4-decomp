#include "types.h"
struct runtime__writeWordAt0xBCLayout {
    char pad0[0xBC];
    s32 unkBC;
};

extern "C" void runtime__writeWordAt0xBC(struct runtime__writeWordAt0xBCLayout *object, s32 value) {
    object->unkBC = value;
}
