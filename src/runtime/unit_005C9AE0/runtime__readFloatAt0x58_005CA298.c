#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CA298_arg0 {
    char pad0[0x58];
    f32 unk58;
};

f32 runtime__readFloatAt0x58_005CA298(struct func_005CA298_arg0 *arg0) {
    return arg0->unk58;
}
