#include "types.h"
struct runtime__writeWordAt0xE8_005EA540Layout {
    char pad0[0xE8];
    s32 unkE8;
};

extern "C" void runtime__writeWordAt0xE8_005EA540(struct runtime__writeWordAt0xE8_005EA540Layout *object, s32 value) {
    object->unkE8 = value;
}
