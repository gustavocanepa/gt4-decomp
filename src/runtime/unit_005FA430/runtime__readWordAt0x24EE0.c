#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FB388_arg0 {
    char pad0[0x24EE0];
    s32 unk24EE0;
};

s32 runtime__readWordAt0x24EE0(struct func_005FB388_arg0 *arg0) {
    return arg0->unk24EE0;
}
