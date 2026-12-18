#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F4F30_arg0 {
    char pad0[0xF8A0];
    s32 unkF8A0;
};

s32 runtime__readWordAt0xF8A0(struct func_005F4F30_arg0 *arg0) {
    return arg0->unkF8A0;
}
