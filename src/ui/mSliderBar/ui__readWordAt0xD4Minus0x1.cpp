#include "types.h"

extern "C" s32 ui__readWordAt0xD4Minus0x1(char *arg0) {
    return *(s32 *)(arg0 + 0xD4) - 1;
}
