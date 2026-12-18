#include "types.h"
extern char D_006235A8[];
char **race__readWordIndexedAt0x88Stride4(char *a, s32 b);
s32 func_00448420(s32 arg0) {
    char **p = race__readWordIndexedAt0x88Stride4(D_006235A8, arg0);
    if (p == 0) return -1;
    return *(s32 *)(*p + 4);
}
