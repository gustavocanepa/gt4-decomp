#include "types.h"
struct Obj { char pad[0x104]; int index; };
#include "stream_record.h"
struct Global { char pad[0xA5B8]; int (*callbacks[16])(int,u8); int flags[16]; };
extern Global *D_0064B4B4;
extern "C" StreamRecord *func_00515EE8(unsigned int);
extern "C" int func_00515F98(int *,Obj *) throw();
extern "C" void func_00531738(void *);
extern "C" int func_00538068(void *);
extern "C" int func_0051AC68(Obj *o,int unused,int arg2,u8 *msg) {
    int out=0x100;
    if (!o) return -1;
    StreamRecord *e=func_00515EE8(*msg);
    if (!e) return 1;
    if (e->state==2) {
        int (*cb)(int,u8)=D_0064B4B4->callbacks[e->type];
        if (cb) cb(arg2,*msg);
        func_00515F98(&out,o);
        if (o->index==out && e->viaHost && D_0064B4B4->flags[e->type]) {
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
