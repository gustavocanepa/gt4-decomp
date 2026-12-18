#include "types.h"

struct Obj_003CB028 { char pad[0x18]; s32 unk18; };

extern "C" void race__clearWordAt0x18(Obj_003CB028 *object) {
    object->unk18 = 0;
}
