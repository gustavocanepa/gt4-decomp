#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00485358_arg0 {
    char pad0[0x98];
    s32 unk98;
};

void engine__setWordAt0x98To1(struct func_00485358_arg0 *arg0) {
    arg0->unk98 = 1;
}
