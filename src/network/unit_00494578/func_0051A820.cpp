#include "types.h"
#include "sync_entry.h"
struct SyncHolderPacket { u8 value, pad; u16 id; u8 type; };
extern "C" SyncEntry *func_00515DD8(unsigned int);
extern "C" void func_00516030(int, int, unsigned int) throw();
extern "C" void *func_005A48D8(void *, int, unsigned int);
extern "C" int func_0051A820(SyncSession *self, int arg1, int arg2, void *payload) {
    SyncHolderPacket *p = (SyncHolderPacket *)payload;
    u8 value;
    if (self->onHolder == 0) {
        if (p->type == 1) {
            value = p->value;
            SyncEntry *e = func_00515DD8(p->id);
            if (e) {
                e->holder = value;
                func_00516030(value, p->id, -2);
            }
        }
    } else {
        if (p->type == 1) {
            SyncEntry *e = func_00515DD8(p->id);
            if (e) { value = p->value; e->holder = value; }
        }
        SyncHolderEvent r;
        func_005A48D8(&r, 0, 0x14);
        r.session = D_0064B4B4->session;
        r.holder = p->value;
        r.id = p->id;
        r.type = p->type;
        r.context = self->holderContext;
        self->onHolder(&r);
    }
    return 6;
}
