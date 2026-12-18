#include "types.h"

struct Obj_003F1748 { char pad[0x1C2]; s8 unk1C2; };

extern "C" void race__clearByteAt0x1C2(Obj_003F1748 *object) {
    object->unk1C2 = 0;
}
