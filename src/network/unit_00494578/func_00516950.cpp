#include "types.h"
#include "peer_message.h"
#include "sync_entry.h"
struct Packet { unsigned char kind, index, b2, b3, b4; char pad5; short id; short zero; char pada[2]; int value, other; char name[0x210]; };
extern char D_00853838[];
extern "C" int func_00516348(const char *, SyncSession *, int) throw();
extern "C" int func_00536568(int);
extern "C" int func_00532588(SyncSession *, int, int, int, void *);
extern "C" void *func_005A4724(void *, const void *, unsigned int);
extern "C" char *func_005A609C(char *, const char *);

extern "C" int func_00516950(int *out, int unused, int a, int value, int b, int other, int c, char *source, const char *name, u32 index, u32 kind) {
    struct Packet p;
    SyncState *g;
    SyncRecord *e;
    SyncRecord *tab;
    int id, i, len, size;
    char *dst;

    if (out == 0) return 23;
    if (source == 0) return 23;
    if (name == 0) return 23;
    if (index >= 16) return 23;
    if (kind >= 64) return 23;
    g = &D_00854038;
    if (g->session == 0) return 23;
    id = func_00516348(name, g->session, kind);
    *out = id;
    if (id != -1) return 0;
    tab = g->records;
    e = &tab[index];
    func_005A609C(p.name, name);
    p.id = id;
    p.kind = func_00536568(kind);
    p.index = index;
    p.b2 = b;
    p.b4 = a;
    p.b3 = c;
    p.zero = 0;
    p.value = D_0064B47C->time + value;
    p.other = other;
    dst = D_00853838;
    func_005A4724(dst, &p, 0x24);
    len = 0x24;
    for (i = 0; i < e->count; i++) {
        size = e->fields[i]->stride * e->fields[i]->count;
        func_005A4724((void *)(len + (int)dst), source + e->offsets[i], size);
        len += size;
    }
    func_00532588(D_00854038.session, kind, 4, len, D_00853838);
    return 0;
}
