/* compiler: ee-gcc2.96-nsa-nosib-as2004 */
typedef unsigned long long Key __attribute__((aligned(4)));
#include "sync_entry.h"
struct P8 { int a, b; };
struct A { char pad0[0x7c]; void (*fn)(P8 *, Key); };
extern A *D_0064B4B0;
extern "C" SyncPeer *func_00535C88(SyncSession *, unsigned int);
extern "C" void func_00531C40(SyncSession *, unsigned int);
extern "C" void *func_005A48D8(void *, int, unsigned int);

extern "C" int func_00532628(SyncSession *self, unsigned int id) {
    SyncPeer *r;
    SyncPeer *s;
    if (id >= 0x40) return 23;
    if (self == 0) return 23;
    r = func_00535C88(self, id);
    s = self->localPeer;
    if (r != 0 && r->word20) {
        if (D_0064B4B4) D_0064B4B4->f08((SyncSession *)self, id);
        if (s->word20 && self->onPeerRemoved) {
            P8 tmp;
            SyncPeerRemovedEvent args;
            D_0064B4B0->fn(&tmp, r->address.value);
            func_005A48D8(&args, 0, sizeof(args));
            args.wordC = r->state;
            args.context = self->peerRemovedContext;
            args.session = self;
            args.id = id;
            args.address = &tmp;
            self->onPeerRemoved(&args);
        }
        func_00531C40(self, id);
        if (s->state == 3) {
            D_0064B4B4->f98((SyncSession *)self, 0, 0, 0);
            return 0;
        }
        return 0;
    }
    if (self->word14C) self->word14C--;
    if (s->state == 3) D_0064B4B4->f98((SyncSession *)self, 0, 0, 0);
    return 0;
}
