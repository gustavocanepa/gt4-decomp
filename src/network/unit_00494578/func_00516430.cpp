#include "player_range.h"
#include "sync_entry.h"
extern "C" PlayerRange *func_0051B8A8(void *, unsigned);
extern "C" int func_00516430(void) {
    SyncSession *h = D_00854038.session;
    if (h == 0) return -1;
    {
        PlayerRange *e = func_0051B8A8(h, h->id);
        if (e == 0) return -1;
        {
            for (int i = 0; i < e->entryCount; i++) {
                int idx = i + e->entryStart;
                if (D_00854038.states[idx] != SYNC_ENTRY_ACTIVE) return idx;
            }
        }
    }
    return -1;
}
