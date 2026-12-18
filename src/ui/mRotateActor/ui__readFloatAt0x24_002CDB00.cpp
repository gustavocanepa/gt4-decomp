#include "types.h"

struct Obj_002CDB00 { char pad[0x24]; f32 unk24; };

extern "C" f32 ui__readFloatAt0x24_002CDB00(Obj_002CDB00 *object) {
    return object->unk24;
}
