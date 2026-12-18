#include "types.h"
struct runtime__readU16At0x20Layout {
    char pad0[0x20];
    u16 unk20;
};

extern "C" u16 runtime__readU16At0x20(struct runtime__readU16At0x20Layout *object) {
    return object->unk20;
}
