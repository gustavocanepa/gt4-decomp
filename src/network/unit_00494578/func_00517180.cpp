#include "sync_entry.h"
struct Reply { unsigned char r; char p; short s; };
extern "C" SyncEntry *func_00515DD8(unsigned) throw();
extern "C" void func_00516030(int, int, unsigned) throw();
extern "C" int func_00536568(int);
extern "C" int func_00532588(SyncSession *, int, int, int, void *);
extern "C" void *func_005A48D8(void *, int, unsigned);
extern "C" int func_00517180(int id) {
    Reply m;
    SyncHolderEvent req;
    short s;
    SyncSession *ctx = D_00854038.session;
    if (!ctx) return 8;
    SyncEntry *e = func_00515DD8(id);
    if (!e) return 8;
    int key = e->owner;
    if (key != ctx->id) {
        if (e->holder == -1) {
            s = id;
            func_00532588(D_00854038.session, key, 0xB, 2, &s);
        } else {
            return 0xB;
        }
    } else if (e->holder == -1) {
        e->holder = key;
        if (!ctx->onHolder) {
            func_00516030(key, id, -2);
        } else {
            func_005A48D8(&req, 0, 20);
            req.session = D_00854038.session;
            void *user = ctx->holderContext;
            req.holder = e->holder;
            req.type = 1;
            req.id = id;
            req.context = user;
            ctx->onHolder(&req);
        }
        int link = e->holder;
        m.s = id;
        m.r = func_00536568(link);
        func_00532588(D_00854038.session, -1, 0xC, 6, &m);
    } else {
        return 0xB;
    }
    return 0;
}
