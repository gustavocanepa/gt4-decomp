#include "types.h"
struct runtime__writeByteAt0x2ALayout {
    char pad0[0x2A];
    s8 unk2A;
};

extern "C" void runtime__writeByteAt0x2A(struct runtime__writeByteAt0x2ALayout *object, s8 value) {
    object->unk2A = value;
}
