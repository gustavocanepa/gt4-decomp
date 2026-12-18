#include "types.h"

f32 race__readFloatAt0x48Via0x10(char *arg0) {
    return *(f32 *)((char *)*(void **)(arg0 + 0x10) + 0x48);
}
