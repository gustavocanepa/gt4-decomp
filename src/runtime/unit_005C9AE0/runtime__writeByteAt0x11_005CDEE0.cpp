#include "types.h"
struct runtime__writeByteAt0x11_005CDEE0Layout {
    char pad0[0x11];
    s8 unk11;
};

extern "C" void runtime__writeByteAt0x11_005CDEE0(struct runtime__writeByteAt0x11_005CDEE0Layout *object, s8 value) {
    object->unk11 = value;
}
