#include "types.h"

extern void *D_00689F50;
extern "C" void *libstream__storeAddress0x689F78At0x0(void *);

struct func_0057DC60_arg0 {
    void *unk0;
    void *unk4;
};

extern "C" void *func_0057DC60(struct func_0057DC60_arg0 *arg0, s32 arg1) {
    void *r0 = libstream__storeAddress0x689F78At0x0(arg0);
    arg0->unk0 = &D_00689F50;
    arg0->unk4 = (void *)(arg1);
    return r0;
}
