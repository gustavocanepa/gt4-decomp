#include "sync_entry.h"
extern SyncSession *D_00854150;
extern "C" SyncEntry *func_00515DD8(unsigned int) throw();
extern "C" int func_00516130(unsigned int) throw();
extern "C" int func_00516260(unsigned int) throw();
extern "C" int func_005162D0(unsigned int arg0) {
    SyncSession *a = D_00854150;
    if (!a) return 8;
    SyncEntry *b = func_00515DD8(arg0);
    if (!b) return 8;
    if (b->owner == a->id) {
        func_00516260(arg0);
        return 0;
    } else {
        func_00516130(arg0);
        return 0;
    }
}
