#include "types.h"

#include "sync_entry.h"

struct Msg {
    u8 b0, b1, b2, b3;
    u16 h4;
    short pad6;
    s32 w8;
    s32 wC;
};
extern "C" {
int func_00532588(void *, int, int, int, const void *);
SyncPeer *func_00535C88(SyncSession *, u32);
s32 func_00536568(s32);
}

extern "C" void func_005310D0(SyncSession *o, u32 idx)
{
    SyncPeer *it;
    Msg m;
    s32 s3 = o->id;
    s32 s4 = 0;

    if (s3 == 0x100) {
        return;
    }
    it = o->localPeer;
    if (it == 0) {
        return;
    }
    m.b1 = func_00536568(s3);
    m.b0 = (u8)it->state;
    m.b2 = (u8)it->word10;
    m.b3 = (u8)it->word14;
    m.w8 = it->word1C;
    m.wC = o->word154;
    if (D_0064B4B4 != 0) {
        s4 = D_0064B4B4->f18(&m.h4);
    } else {
        m.h4 = 0;
    }
    if (s4 == 0) {
        if (idx == (u32)-1) {
            idx = 0;
            do {
                it = func_00535C88(o, idx);
                if (it != 0 && it->word20 != 0 && (s32)idx != s3) {
                    func_00532588(o, idx, 0x16, 0x10, &m);
                }
                idx++;
            } while (idx < 0x40);
        } else {
            func_00532588(o, idx, 0x16, 0x10, &m);
        }
    }
}
