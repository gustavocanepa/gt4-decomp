#include "types.h"
struct libstream__clearWordAt0x500Layout {
    char pad0[0x500];
    s32 unk500;
};

extern "C" void libstream__clearWordAt0x500(struct libstream__clearWordAt0x500Layout *object) {
    object->unk500 = 0;
}
