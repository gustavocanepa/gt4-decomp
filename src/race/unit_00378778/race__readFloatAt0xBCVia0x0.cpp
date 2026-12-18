#include "types.h"

extern "C" f32 race__readFloatAt0xBCVia0x0(void *arg0) {
    return *(f32 *)((char *)*(void **)arg0 + 0xBC);
}
