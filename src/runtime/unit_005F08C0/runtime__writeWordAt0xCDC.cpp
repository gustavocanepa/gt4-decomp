#include "types.h"
struct runtime__writeWordAt0xCDCLayout {
    char pad0[0xCDC];
    s32 unkCDC;
};

extern "C" void runtime__writeWordAt0xCDC(struct runtime__writeWordAt0xCDCLayout *object, s32 value) {
    object->unkCDC = value;
}
