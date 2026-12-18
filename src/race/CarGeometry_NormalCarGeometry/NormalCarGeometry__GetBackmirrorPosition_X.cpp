#include "types.h"

struct Obj;

extern "C" char *race__readWordAt0x50Via0x8OrZero(Obj *arg0);

extern "C" f32 NormalCarGeometry__GetBackmirrorPosition_X(Obj *arg0) {
    return *(f32 *)(race__readWordAt0x50Via0x8OrZero(arg0) + 0x88);
}
