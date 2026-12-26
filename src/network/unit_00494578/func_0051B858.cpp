extern "C" char *func_005316F8(unsigned);
extern "C" void *func_005A48D8(void *, int, unsigned);
#include "sync_entry.h"
#include "player_range.h"
extern PlayerRange **D_00863770;
extern "C" void *func_0051B858() {
    D_00863770 = (PlayerRange **)func_005316F8(0x100);
    SyncState *p = D_0064B4B4;
    if (p) p->word10C = 0;
    return func_005A48D8(D_00863770, 0, 0x100);
}
