#include "peer_message.h"
#include "sync_session.h"

struct Entry { PeerAddress p; int n,z,arg,time; int *obj; unsigned int idx; };
struct Msg { int a; signed char idx,kind; char pad[10]; };
extern Entry D_008A05B0[];
extern "C" int func_00534A08() throw();
extern "C" int func_00531CA8() throw();
extern "C" int func_0052EAF8(signed char,int *,unsigned int,int,int,int,Msg *) throw();
extern "C" SyncPeer *func_00535C88(SyncSession *,unsigned int);
extern "C" PeerAddress func_00535D78(int *);
extern "C" int func_00534CB0(int *obj,unsigned int idx,int arg) {
    Msg m;
    if (!obj) return 23;
    if (idx >= 64 && idx != 65535) return 23;
    if (!arg) return 23;
    if (idx == (unsigned int)-1) return 8;
    int id = func_00534A08();
    if (id == 127) return 25;
    Entry *e = D_008A05B0 + id;
    m.a=0; m.kind=1; m.idx=id;
    func_0052EAF8(-128,obj,idx,0,1,8,&m);
    int n;
    if (idx == 65535) {
        PeerAddress p = func_00535D78(obj);
        NetworkSettings *g = D_0064B47C;
        e->obj=0;
        e->p=p;
        n=g->messagePort;
        e->idx=64;
    } else {
        SyncPeer *p = func_00535C88((SyncSession *)obj,idx);
        if (!p) return 23;
        __builtin_memcpy(&e->p,&p->address,8);
        e->obj=obj;
        n=p->word8;
        e->idx=idx;
    }
    e->n=n; e->arg=arg; e->z=0;
    e->time=func_00531CA8();
    return 0;
}
