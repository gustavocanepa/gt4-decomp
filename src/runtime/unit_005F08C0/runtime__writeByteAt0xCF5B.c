#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3C78_arg0 {
    char pad0[0xCF5B];
    s8 unkCF5B;
};

void runtime__writeByteAt0xCF5B(struct func_005F3C78_arg0 *arg0, s8 arg1) {
    arg0->unkCF5B = arg1;
}
