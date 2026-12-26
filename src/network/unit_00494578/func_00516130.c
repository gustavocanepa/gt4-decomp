/* Releases a shared-data entry: tells the release callback, frees the entry and its buffers and empties its cell.
   The id stays free for reuse if it lies in its owner's range; otherwise its state is cleared. */
#include "player_range.h"
#include "sync_entry.h"
SyncEntry *func_00515DD8(unsigned int);
void func_005160C0(unsigned int, int);
PlayerRange *func_0051B8A8(void *, unsigned int);
void func_00531738(void *);

int func_00516130(int id) {
    SyncEntry *p;
    SyncSession *mgr = D_00854038.session;
    PlayerRange *q;
    if (mgr == 0)
        return 8;
    p = func_00515DD8(id);
    if (p == 0)
        return 8;
    func_005160C0(p->owner, id);
    p = func_00515DD8(id);
    if (p != 0) {
        D_00854038.states[id] = 1;
        q = func_0051B8A8(mgr, p->owner);
        if (q != 0) {
            if (id < q->entryStart || id >= q->entryStart + q->entryCount)
                D_00854038.states[id] = 0;
        }
        func_00531738(&p->previous);
        func_00531738(&p->data);
        func_00531738(&p->peerStamps);
        func_00531738(&p->fieldStamps);
        D_00854038.entries[id] = 0;
        func_00531738(&p);
    }
    return 0;
}
