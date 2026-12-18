#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_003D3030_arg0 {
    char pad0[0x967C];
    s32 unk967C;
};

s32 race__readWordAt0x967C(struct func_003D3030_arg0 *arg0) {
    return arg0->unk967C;
}
