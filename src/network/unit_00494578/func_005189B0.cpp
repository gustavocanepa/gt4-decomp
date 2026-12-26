#include "peer_message.h"
#include "player_range.h"
#include "sync_entry.h"
extern "C" SyncEntry *func_00515DD8(unsigned int);
extern "C" int func_00517798(unsigned int, unsigned char, unsigned char);
extern "C" int func_005178D8(int, unsigned int);
extern "C" PlayerRange *func_0051B8A8(void *, unsigned int);

extern "C" void func_005189B0() {
    SyncSession *o = D_00854038.session;
    if (o == 0) return;
    unsigned int id = o->id;
    if (id >= 0x40) return;
    for (int i = 0; i < D_00854038.entryCount; i++) {
        if (D_00854038.states[i] != SYNC_ENTRY_ACTIVE) continue;
        SyncEntry *nd = func_00515DD8(i);
        if (nd == 0) continue;
        if (!(id == nd->holder || (nd->holder == -1 && id == nd->owner))) continue;
        unsigned int a = nd->stamp;
        if (a == 0 || (nd->interval != 0 && a + nd->interval < D_0064B47C->time)) {
            func_005178D8(-1, i);
        } else {
            for (int j = 0; j < o->peerCount; j++) {
                if (func_0051B8A8(o, j) != 0) {
                    SyncEntry *n2 = func_00515DD8(i);
                    if (n2 != 0 && j != id && n2->peerStamps[j] == 0) func_005178D8(j, i);
                }
            }
            func_00517798(i, 0, 0);
        }
    }
}
