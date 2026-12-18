#include "types.h"

struct S_004901C8 { char pad[0xC]; s32 unkC; };

extern "C" void engine__clearWordAt0xC(S_004901C8 *object) {
    object->unkC = 0;
}
