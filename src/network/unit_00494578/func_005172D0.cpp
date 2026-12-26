#include "sync_entry.h"
extern "C" SyncEntry *func_00515DD8(unsigned) throw();
extern "C" void func_00516030(int, int, unsigned) throw();
extern "C" int func_00517798(unsigned int, unsigned char, unsigned char);
extern "C" int func_00532588(SyncSession *, int, int, int, void *);
extern "C" void *func_005A48D8(void *, int, unsigned);
extern "C" int func_005172D0(int id) {
    SyncHolderEvent req;
    short sid;
    SyncSession *ctx = D_00854038.session;
    if (!ctx) return 8;
    SyncEntry *e = func_00515DD8(id);
    if (!e) return 8;
    if (e->holder == ctx->id) {
        e->holder = -1;
        if (!ctx->onHolder) {
            func_00516030(-1, id, -2);
        } else {
            func_005A48D8(&req, 0, 20);
            void *user = ctx->holderContext;
            req.session = D_00854038.session;
            req.holder = e->holder;
            req.type = 4;
            req.context = user;
            req.id = id;
            ctx->onHolder(&req);
        }
        sid = id;
        func_00517798(id, 0x50, 1);
        func_00532588(D_00854038.session, -1, 13, 2, &sid);
        return 0;
    }
    return 8;
}
