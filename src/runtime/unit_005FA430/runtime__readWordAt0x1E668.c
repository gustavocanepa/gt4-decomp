#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FD8A0_arg0 {
    char pad0[0x1E668];
    s32 unk1E668;
};

s32 runtime__readWordAt0x1E668(struct func_005FD8A0_arg0 *arg0) {
    return arg0->unk1E668;
}
