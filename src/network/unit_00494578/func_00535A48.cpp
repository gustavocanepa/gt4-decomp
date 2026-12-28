#include "types.h"

struct Vt {
    s32 unk0;
    void (*fn)(s32);
};

struct Holder {
    char pad[4];
    struct Vt *vt;
};

#include "sync_session.h"

extern struct Vt *D_0064B4B8;

extern "C" void func_00535C10(char *arg0);
extern "C" SyncPeer *func_00535C88(SyncSession *arg0, u32 arg1);
extern "C" void *func_005A48D8(void *, int, unsigned int);

extern "C" s32 func_00535A48(SyncSession *arg0) {
    u32 i = 0;
    if (arg0->transport != 0) {
        D_0064B4B8->fn((s32)arg0->transport);
        arg0->transport = 0;
    }
    do {
        SyncPeer *p = func_00535C88(arg0, i);
        i++;
        if (p != 0) {
            func_005A48D8(p, 0, 0x2C);
        }
    } while (i < 0x40);
    arg0->id = 0x100;
    arg0->hostId = 0x100;
    arg0->word148 = -1;
    arg0->word144 = 0;
    arg0->localPeer = 0;
    arg0->onPeer = 0;
    arg0->peerContext = 0;
    arg0->onPeerRemoved = 0;
    arg0->peerRemovedContext = 0;
    arg0->word14C = 0;
    func_00535C10((char *)arg0);
    return 0;
}
