#include "types.h"
struct runtime__writeWordAt0xFCLayout {
    char pad0[0xFC];
    s32 unkFC;
};

extern "C" void runtime__writeWordAt0xFC(struct runtime__writeWordAt0xFCLayout *object, s32 value) {
    object->unkFC = value;
}
