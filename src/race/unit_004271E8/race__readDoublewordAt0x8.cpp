#include "types.h"

struct Obj_004454C8 {
    char pad[0x8];
    s64 unk8;
};

extern "C" s64 race__readDoublewordAt0x8(struct Obj_004454C8 *object) {
    return object->unk8;
}
