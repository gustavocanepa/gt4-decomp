/* Project default compiler (strict aliasing): no `compiler:` marker. Under
   ee-gcc2.96-no-strict-aliasing the `p.id` store is scheduled before the `p.kind` store. */
#include "peer_message.h"
#include "sync_entry.h"
struct Out { char flags[8]; int count; int index; };
/* Same header as func_00516950.cpp's Packet, with the short name of an update packet. */
struct Packet {
    unsigned char kind, index, active, b3, b2;
    char pad5;
    short owner;
    short id;
    char pada[2];
    int value, other;
    char name[0x1c];
};
extern SyncRecord D_0085C330[16];
extern char D_00853C38[];
extern "C" SyncEntry *func_00515DD8(unsigned int);
extern "C" void func_005173E8(Out *, unsigned int);
extern "C" int func_00536568(int);
extern "C" char *func_005A609C(char *, const char *);
extern "C" void *func_005A4724(void *, const void *, unsigned int);
/* func_00517798.cpp declares the next one void with an int second argument; here the object
   pointer is passed and the status is read. */
extern "C" int func_00519A20(signed char, SyncSession *, int, int, int, void *, void *);
extern "C" int func_00532588(SyncSession *, int, int, int, void *);

enum { HEADER_SIZE = 0x24, PACKET_MAX = 0x1fe };

extern "C" int func_005178D8(int target, unsigned int id) {
    Packet p;
    Out extra;
    SyncEntry *n = func_00515DD8(id);
    if (n == 0) return 10;
    SyncState *g = &D_00854038;
    SyncSession *cur = g->session;
    if (cur == 0) return 8;
    if (n->filter) {
        if (target == -1) func_005173E8(&extra, id);
        else if (g->filters[n->filter](target, id) == 0) return 0;
    }
    SyncRecord *rec = D_0085C330 + n->layout;
    if (rec == 0) return 10;
    if (n->holder != -1 && n->holder != cur->id) return 8;
    p.kind = func_00536568(n->owner);
    p.id = id;
    p.owner = n->holder;
    p.index = n->layout;
    p.active = n->filter;
    p.b2 = n->attr2;
    p.b3 = n->attr3;
    p.value = n->time2C;
    p.other = n->interval;
    func_005A609C(p.name, n->name);
    char *dst = D_00853C38;
    func_005A4724(dst, &p, HEADER_SIZE);
    int len = HEADER_SIZE;
    for (int i = 0; i < rec->count; i++) {
        /* One scratch pointer: first the field's descriptor, then its bytes in the node.
           (A separate `SyncField *` gives the descriptor $v1 and the table base $a1.) */
        void *q = rec->fields[i];
        if (q == 0) return 10;
        int size = ((SyncField *)q)->stride * ((SyncField *)q)->count;
        if (PACKET_MAX - len < size) break;
        q = n->data + rec->offsets[i];
        func_005A4724(D_00853C38 + len, q, size);
        len += size;
        n->fieldStamps[i] = D_0064B47C->time;
    }
    int result;
    if (n->filter && target == -1) result = func_00519A20(0x50, cur, 0, 4, len, D_00853C38, &extra);
    else result = func_00532588(cur, target, 4, len, D_00853C38);
    if (target == -1) {
        n->stamp = D_0064B47C->time;
        func_005A4724(n->previous, n->data, rec->size);
    } else if (result == 0) {
        n->peerStamps[target] = D_0064B47C->time;
    }
    return 0;
}
