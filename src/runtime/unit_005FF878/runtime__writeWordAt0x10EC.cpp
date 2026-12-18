#include "types.h"
struct runtime__writeWordAt0x10ECLayout {
    char pad0[0x10EC];
    s32 unk10EC;
};

extern "C" void runtime__writeWordAt0x10EC(struct runtime__writeWordAt0x10ECLayout *object, s32 value) {
    object->unk10EC = value;
}
