#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3ED8_arg0 {
    char pad0[0xE304];
    s32 unkE304;
};

void runtime__clearWordAt0xE304(struct func_005F3ED8_arg0 *arg0) {
    arg0->unkE304 = 0;
}
