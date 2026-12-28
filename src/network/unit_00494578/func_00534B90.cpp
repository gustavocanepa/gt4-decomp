#include "sync_entry.h"
struct Pair { unsigned int a,b; };
struct Data { Pair p; int n; };
struct Entry { Pair p; int n,z; void (*cb)(); int time; SyncSession *obj; unsigned int idx; };
struct Msg { int a; signed char idx,kind; char pad[10]; };
struct Global { char pad[0x5c]; int n; };
extern Entry D_008A05B0[];
extern Global *D_0064B47C;
extern "C" void func_00534A50();
extern "C" int func_00534A08() throw();
extern "C" int func_00531CA8() throw();
extern "C" int func_0052EAF8(signed char,int *,unsigned int,int,int,int,Msg *) throw();
extern "C" SyncPeer *func_00535C88(SyncSession *,unsigned int);
extern "C" void func_00534B90(unsigned int idx) {
    Msg m;
    if (idx < 64) {
        m.kind=1;
        m.idx=func_00534A08();
        if (m.idx != 127) {
            SyncState *o=D_0064B4B4;
            if (o) {
                SyncSession *obj=o->session;
                Entry *e=D_008A05B0+(unsigned char)m.idx;
                if (obj) {
                    m.a=D_0064B47C->n;
                    func_0052EAF8(-128,(int *)obj,idx,0,1,8,&m);
                    SyncPeer *p=func_00535C88(obj,idx);
                    if (p) {
                        e->time=func_00531CA8();
                        e->cb=func_00534A50;
                        e->obj=D_0064B4B4->session;
                        __builtin_memcpy(&e->p,&p->address,8);
                        e->n=p->word8;
                        e->z=1;
                        e->idx=idx;
                    }
                }
            }
        }
    }
}
