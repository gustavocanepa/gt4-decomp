#include "types.h"

struct Obj { char pad[0x8]; s64 *ptr8; };

extern "C" s64 race__readDoublewordAt0x0Via0x8(Obj *arg0) {
    return *arg0->ptr8;
}
