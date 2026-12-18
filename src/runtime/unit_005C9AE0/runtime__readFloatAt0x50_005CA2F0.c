#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CA2F0_arg0 {
    char pad0[0x50];
    f32 unk50;
};

f32 runtime__readFloatAt0x50_005CA2F0(struct func_005CA2F0_arg0 *arg0) {
    return arg0->unk50;
}
