#include "sync_entry.h"

struct Cfg {
    char pad[0x5C];
    int w5C;
};
struct SyncSetupPacket {
    int w0;
    unsigned short h4;
    unsigned short h6;
};
struct Handle {
    int w0;
    int w4;
    int w8;
    int wC;
    int w10;
};
extern Cfg *D_0064B47C;
extern "C" void func_005310D0(SyncSession *, int) throw();
extern "C" void func_005316E8(int) throw();
extern "C" int func_00534990(SyncSession *, int) throw();

extern "C" int func_00537280(SyncSession *o, int unused, int peer, void *payload) {
    unsigned s6 = peer;
    SyncSetupPacket *s3 = (SyncSetupPacket *)payload;
    PlayerRange *s1;
    int s5;
    if (o == 0) return -1;
    if (s6 >= 0x40) return -1;
    if (D_0064B4B4 != 0 && D_0064B4B4->status108 != 0) return 8;
    s5 = o->id;
    if (s5 == 0x100) return -1;
    if (D_0064B4B4 != 0) s1 = D_0064B4B4->f48(o, s5);
    else s1 = 0;
    if (s1 == 0) return -1;
    if (D_0064B4B4 != 0 && D_0064B4B4->mode11C == 1) {
        D_0064B4B4->f1C(o);
        if (D_0064B4B4->onComplete != 0) {
            SyncCompletionEvent sp;
            sp.context = D_0064B4B4->completionContext;
            sp.code = 7;
            D_0064B4B4->onComplete(&sp);
            D_0064B4B4->onComplete = 0;
            D_0064B4B4->completionContext = 0;
        }
        return 8;
    }
    if (o->localPeer == 0) return -1;
    o->localPeer->state = SYNC_PEER_4;
    func_005310D0(o, -1);
    if (D_0064B4B4 != 0) {
        D_0064B4B4->f44(o, s6);
        if (D_0064B4B4 != 0) D_0064B4B4->status108 = 1;
    }
    func_005316E8(s3->w0);
    {
        Cfg *cfg = D_0064B47C;
        s1->joinTime = cfg->w5C;
        s1->entryStart = s3->h4;
        s1->start = s3->h6;
    }
    func_00534990(o, 1);
    if (D_0064B4B4 != 0) {
        D_0064B4B4->fE4(o, -1);
        if (D_0064B4B4 != 0) D_0064B4B4->f0C(o, s5);
    }
    return 8;
}
