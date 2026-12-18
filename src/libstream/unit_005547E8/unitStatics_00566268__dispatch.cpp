#include "types.h"

struct S001C4BA8 {
    char pad[0x68];
    void *f68;
};

extern char D_006550F8[];
extern char D_00689C88[];

extern "C" void func_00565D60(void *a0);
extern "C" void libstream__resetVptrAndDeleteIfOwned_005659F8(struct S001C4BA8 *arg0, s32 arg1);

extern "C" void unitStatics_00566268__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            func_00565D60(D_006550F8);
        }
        if (initialize == 0) {
            struct S001C4BA8 *w = (struct S001C4BA8 *)D_006550F8;
            w->f68 = D_00689C88;
            libstream__resetVptrAndDeleteIfOwned_005659F8(w, 0);
        }
    }
}
