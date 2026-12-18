#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FD7C0_arg0 {
    char pad0[0x1E634];
    s32 unk1E634;
};

void runtime__clearWordAt0x1E634(struct func_005FD7C0_arg0 *arg0) {
    arg0->unk1E634 = 0;
}
