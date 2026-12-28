/* compiler: ee-gcc2.96-nogcse */
#include "types.h"
#include "sync_session.h"
#include "peer_message.h"

struct Obj;

struct VtA {
    char pad0[8];
    void (*f8)(Obj *);
    char pad0C[0x18 - 0xC];
    s32 (*f18)();
};
struct VtB {
    char pad0[0x38];
    void (*f38)(s32);
};
struct VtD {
    char pad0[0x1C];
    int (*f1C)(s32);
};
struct Arg {
    Obj *self;
    s32 a4;
    s32 a8;
    s32 aC;
    s32 a10;
};
struct Obj {
    char pad0[0x12C];
    void (*cb)(Arg *);
    s32 unk130;
    char pad134[0x144 - 0x134];
    s32 state;
    char pad148[0x158 - 0x148];
    s32 unk158;
    char pad15C[4];
    s32 unk160;
    s32 unk164;
    char pad168[0x17C - 0x168];
    u8 unk17C;
    char pad17D[3];
    char blk[1];
};

extern VtA *D_0064B4AC;
extern VtB *D_0064B4B8;
extern VtD *D_0064B4A8;
extern s32 D_0064B4F0;

extern "C" {
s32 func_00535A48(SyncSession *);
int func_0053A860(void *);
int func_0053A890(void *, u32 *);
void *func_005A48D8(void *, int, unsigned int);
}

extern "C" s32 func_005354B8(Obj *o)
{
    Arg a;
    if (o == 0) {
        return 0x17;
    }
    if (D_0064B4AC != 0 && D_0064B4AC->f18() != 0) {
        D_0064B4AC->f8(o);
    }
    if ((u32)(o->state - 1) < 4) {
        o->state = 5;
        if (D_0064B4F0 != 0 && o->unk158 == 2) {
            D_0064B4B8->f38(o->unk164);
            char *timer;
            if (o->cb == 0) {
                timer = o->blk;
                func_0053A860(timer);
                for (;;) {
                    u32 sp20;
                    D_0064B4BC->service(D_0064B4F4);
                    func_0053A890(timer, &sp20);
                    if (sp20 >= 0x1F4) break;
                }
            } else {
                func_0053A860(o->blk);
                o->unk17C = 1;
            }
        }
        if (o->unk158 != 2) {
            D_0064B4A8->f1C(o->unk160);
            if (o->cb != 0) {
                o->state = 0;
                func_005A48D8(&a, 0, 0x14);
                a.self = o;
                a.a10 = o->unk130;
                a.a4 = 0;
                a.a8 = 0;
                a.aC = 0;
                o->cb(&a);
            }
        }
        if (o->unk17C == 0) {
            func_00535A48((SyncSession *)o);
        }
    }
    D_0064B4B0->clear(&D_0064B47C->address50);
    D_0064B47C->port58 = 0;
    return 0;
}
