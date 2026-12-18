#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FE560_arg0 {
    char pad0[0xF050];
    s32 unkF050;
};

s32 runtime__readWordAt0xF050(struct func_005FE560_arg0 *arg0) {
    return arg0->unkF050;
}
