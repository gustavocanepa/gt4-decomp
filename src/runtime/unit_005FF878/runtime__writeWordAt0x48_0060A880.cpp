#include "types.h"
struct runtime__writeWordAt0x48_0060A880Layout {
    char pad0[0x48];
    s32 unk48;
};

extern "C" void runtime__writeWordAt0x48_0060A880(struct runtime__writeWordAt0x48_0060A880Layout *object, s32 value) {
    object->unk48 = value;
}
