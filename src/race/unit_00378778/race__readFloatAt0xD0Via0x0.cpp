#include "types.h"

extern "C" f32 race__readFloatAt0xD0Via0x0(void *arg0) {
    return *(f32 *)((char *)*(void **)arg0 + 0xD0);
}
