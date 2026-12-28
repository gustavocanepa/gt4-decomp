#include "types.h"
#include "sync_entry.h"
extern "C" StreamRecord *func_00515EE8(unsigned int);
extern "C" int func_00515F98(int *,SyncSession *) throw();
extern "C" void func_00531738(void *);
extern "C" int func_00538068(void *);
extern "C" int func_0051AC68(SyncSession *o,int unused,int arg2,void *payload) {
    u8 *msg = (u8 *)payload;
    int out=0x100;
    if (!o) return -1;
    StreamRecord *e=func_00515EE8(*msg);
    if (!e) return 1;
    if (e->state==2) {
        int (*cb)(int,u8)=D_0064B4B4->onStreamClose[e->type];
        if (cb) cb(arg2,*msg);
        func_00515F98(&out,o);
        if (o->id==out && e->viaHost && D_0064B4B4->hostedStreams[e->type]) {
            e->closing=1;
        } else {
            e->state=1;
            if (e->buffered) {
                char **p=&e->base;
                func_00531738(p);
                func_00538068(&e->stream);
                *p=0;
                e->end=0;
            }
        }
    }
    return 1;
}
