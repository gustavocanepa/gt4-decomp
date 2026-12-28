#include "types.h"
#include "sync_entry.h"

struct SyncPlayerRangePacket { u8 id; char pad[7]; u16 a,b,c,d,e; char pad12[4]; char text[1]; };
#include "player_range.h"
extern "C" PlayerRange *func_0051B8A8(void *, unsigned int);
extern "C" PlayerRange *func_0051B968(void *, unsigned int);
extern "C" void func_00518EE0(SyncSession *, unsigned int) throw();
extern "C" char *func_005A609C(char *, const char *);
extern "C" int func_0051B210(SyncSession *self, int arg1, int arg2, void *payload) {
    SyncPlayerRangePacket *p = (SyncPlayerRangePacket *)payload;
    if (self == 0) return 0x24;
    SyncPeer *state = self->localPeer;
    if (state == 0) return 0x24;
    if ((unsigned)(state->state - 4) < 2) {
    u8 id = p->id;
    if (id >= 0x40) return 0x24;
    PlayerRange *e = func_0051B8A8(self, id);
    if (e == 0) {
        e = func_0051B968(self, id);
        if (e == 0) return 0x24;
    }
    e->word4 = p->a;
    e->entryStart = p->b;
    e->entryCount = p->c;
    e->start = p->d;
    e->count = p->e;
    func_005A609C(e->name, p->text);
    if (e->joinTime == 0) func_00518EE0(self, id);
    }
    return 0x24;
}
