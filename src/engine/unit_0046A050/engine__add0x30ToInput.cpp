#include "types.h"

struct S { char pad[0x30]; u8 unk30; };

extern "C" void *engine__add0x30ToInput(S *arg0) {
    return &arg0->unk30;
}
