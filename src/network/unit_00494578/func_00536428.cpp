#include "sync_session.h"

extern "C" SyncPeer *func_00535C88(SyncSession *arg0, unsigned int arg1);

extern "C" int func_00536428(int arg0, unsigned int arg1, int *arg2) {
    if (arg0 == 0) {
        return 0x17;
    }
    if (arg1 >= 0x40U) {
        return 0x17;
    }
    if (arg2 == 0) {
        return 0x17;
    }
    *arg2 = 0xFFFFFF;
    SyncPeer *temp = func_00535C88((SyncSession *)arg0, arg1);
    if (temp == 0) {
        return 0x17;
    }
    if (temp->word20 != 0) {
        *arg2 = 1;
    } else {
        *arg2 = 0;
    }
    return 0x1E;
}
