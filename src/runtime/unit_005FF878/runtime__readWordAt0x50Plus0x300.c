#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0060E7C8_arg0 {
    char pad0[0x50];
    s32 unk50;
};

s32 runtime__readWordAt0x50Plus0x300(struct func_0060E7C8_arg0 *arg0) {
    return arg0->unk50 + 0x300;
}
