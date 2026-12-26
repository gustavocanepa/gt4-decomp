#include "types.h"
#include "sync_entry.h"
#include "player_range.h"
extern PlayerRange **D_00863770;
void func_0051B9B8(void *a, u32 b);
void func_0051B9F0(void *arg0) {
    s32 i;
    if (arg0 != 0) {
        if (D_00863770 != 0) {
            for (i = 0; i < 0x40; i++) func_0051B9B8(arg0, i);
        }
    }
    {
        SyncState *p = D_0064B4B4;
        if (p != 0) p->word10C = 0;
    }
}
