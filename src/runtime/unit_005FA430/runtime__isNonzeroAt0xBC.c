#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FBA38_arg0 {
    char pad0[0xBC];
    s32 unkBC;
};

s32 runtime__isNonzeroAt0xBC(struct func_005FBA38_arg0 *arg0) {
    return arg0->unkBC != 0;
}
