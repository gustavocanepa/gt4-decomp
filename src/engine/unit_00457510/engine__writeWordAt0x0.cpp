#include "types.h"
struct engine__writeWordAt0x0Layout {
    s32 unk0;
};

extern "C" void engine__writeWordAt0x0(struct engine__writeWordAt0x0Layout *object, s32 value) {
    object->unk0 = value;
}
