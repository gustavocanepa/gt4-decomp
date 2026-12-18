#include "types.h"
struct runtime__writeWordAt0x10FCLayout {
    char pad0[0x10FC];
    s32 unk10FC;
};

extern "C" void runtime__writeWordAt0x10FC(struct runtime__writeWordAt0x10FCLayout *object, s32 value) {
    object->unk10FC = value;
}
