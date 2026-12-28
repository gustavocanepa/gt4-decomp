#include "sync_session.h"
/* Legacy reset-only view of SyncState. Tuned typed equivalent is still three stores off;
 * keep existing exact PS2 word layout until the cleanup can be reconciled independently. */
struct Global { char pad[0x104]; int a,b,c,d,e,f,g,h,i,j,k,l,m; };
extern Global D_00854038;
extern Global *D_0064B4B4;
extern "C" {
int func_00534990(SyncSession *, int);
int func_00536568(int);
int func_00532588(void *, int, int, int, const void *);
int func_00518C80() throw();
int func_005164D0() throw();
extern "C" void func_0051B9F0(void *);
void func_005310D0(SyncSession *, unsigned int);
SyncSession *func_00535A18(unsigned int);
int func_00518B58(SyncSession *, int) throw();
}
extern "C" int func_00518D28(SyncSession *o) {
    unsigned char buf;
    if (!o) return 0x17;
    Global *g=&D_00854038;
    if (!g->f) return 0x10;
    func_00534990(o,0);
    buf=func_00536568(o->id);
    func_00532588(o,-1,0x12,1,&buf);
    func_00518C80();
    func_005164D0();
    func_0051B9F0(o);
    g->f=0;
    SyncPeer *s=o->localPeer;
    Global *q=D_0064B4B4;
    q->b=0;
    q->c=0;
    if (!s) return 0x17;
    s->state=SYNC_PEER_2;
    s->word10=0;
    s->word14=0;
    func_005310D0(o,-1);
    for (int i=0;i<4;i++) {
        SyncSession *r=func_00535A18(i);
        if (r) {
            func_00518B58(r,0x100);
            o->onHolder=0; o->holderContext=0; o->acceptHolder=0; o->acceptContext=0;
        }
    }
    Global *q2=D_0064B4B4;
    Global *t=&D_00854038;
    t->i=0;
    q2->m=0;
    t->h=0;
    t->a=0;
    q2->k=0; q2->l=0; q2->j=0;
    return 0;
}
