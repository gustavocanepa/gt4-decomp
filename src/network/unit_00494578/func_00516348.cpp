#include "player_range.h"
#include "sync_entry.h"
extern "C" SyncEntry *func_00515DD8(unsigned int) throw();
extern "C" PlayerRange *func_0051B8A8(void *, unsigned int);
extern "C" int func_0057F238(const char *, const char *) throw();

extern "C" int func_00516348(const char *s, SyncSession *session, int player) {
    PlayerRange *r;
    int i;
    int idx;
    if (s != 0) {
    r = func_0051B8A8(session, player);
    if (r != 0) {
    i = 0;
    if (r->entryCount > 0) {
        do {
            idx = i + r->entryStart;
            i++;
            if (D_00854038.states[idx] == SYNC_ENTRY_ACTIVE) {
                SyncEntry *q = func_00515DD8(idx);
                if (q != 0 && func_0057F238(q->name, s) == 0) {
                    return idx;
                }
            }
        } while (i < r->entryCount);
    }
    }
    }
    return -1;
}
