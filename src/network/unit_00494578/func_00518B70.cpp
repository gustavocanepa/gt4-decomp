#include "sync_entry.h"
extern "C" SyncPeer *func_00535C88(SyncSession *, unsigned int);
extern "C" int func_00518B70() {
    SyncSession *self = D_00854038.session;
    int i = 0;
    if (self == 0) return 0;
    if (D_0064B4B4->word10C == 0) {
    SyncPeer *info = self->localPeer;
    int result = 8;
    if (info != 0) {
    if ((int)__builtin_expect((unsigned int)(info->state - 4) < 2U, 1)) {
        do {
            if (i != self->id) {
                SyncPeer *e = func_00535C88(self, i);
                if (e != 0 && e->word20 == 1 && e->state == SYNC_PEER_0) return 0;
            }
            i++;
        } while (i < 0x40);
        D_0064B4B4->word10C = 1;
        if (D_00854038.onComplete != 0) {
            SyncCompletionEvent pk;
            pk.code = 0;
            pk.context = D_00854038.completionContext;
            D_00854038.onComplete(&pk);
            D_00854038.onComplete = 0;
            D_00854038.completionContext = 0;
        }
    }
    result = 0;
    }
    return result;
    }
    return 0;
}
