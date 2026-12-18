#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_004F7E28_arg0 {
    char pad0[0x5A8];
    s32 unk5A8;
};

s32 network__readWordAt0x5A8Plus0x1ED(struct func_004F7E28_arg0 *arg0) {
    return arg0->unk5A8 + 0x1ED;
}
