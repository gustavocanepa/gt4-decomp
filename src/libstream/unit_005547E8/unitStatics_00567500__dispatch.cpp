#include "types.h"

struct S001C4BA8 {
    char pad[0x68];
    void *f68;
};

extern char D_00655290[];
extern char D_00689CD8[];

extern "C" void func_00566DA8(void *a0);
extern "C" void libstream__resetVptrAndDeleteIfOwned_005659F8(struct S001C4BA8 *arg0, s32 arg1);

extern "C" void unitStatics_00567500__dispatch(s32 initialize, s32 priority)
{
    if (priority == 0xFFFF) {
        if (initialize == 1) {
            func_00566DA8(D_00655290);
        }
        if (initialize == 0) {
            struct S001C4BA8 *w = (struct S001C4BA8 *)D_00655290;
            w->f68 = D_00689CD8;
            libstream__resetVptrAndDeleteIfOwned_005659F8(w, 0);
        }
    }
}
