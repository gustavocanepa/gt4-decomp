/* Creates a 0xEC-byte network host from cfg: copies the settings and the six callbacks, allocates the per-peer
 * tables (count entries of 0x44 bytes plus two int arrays), clears them, then registers the host (func_0052D200)
 * with a fresh id from func_00539528, retrying up to ten times while the id is taken (0xD301). When cfg->flag is
 * set it also allocates up to 64 channels (0x18 bytes each, with a count-sized buffer per channel) and a 3-byte
 * per-peer array. Returns the registration result, or 100 when an allocation fails. Written in C with the default
 * (strict aliasing) compiler. The six callbacks have distinct function-pointer types, count is read as an int, and
 * the x14/x18 fields are void * and char *; those alias sets give the original's load and store order. Field and
 * callback names are placeholders. */
#include "network_memory.h"

typedef void (*F0)(int);
typedef void (*F1)(int, int);
typedef void (*F2)(int, int, int);
typedef int (*F3)(int);
typedef int (*F4)(int, int);
typedef int (*F5)(int, int, int);
typedef struct Ent44 Ent44;
struct Ent44 { int f0; int f4; int f8; char pad[0x44 - 0xC]; };
typedef struct Ent18 Ent18;
struct Ent18 { int f0; char pad[0x14 - 4]; void *f14; };
typedef struct Cfg Cfg;
struct Cfg {
    int x0;
    int count;
    int x8;
    int flag;
    unsigned int channels;
    void *x14;
    char *x18;
    F0 cb0; F1 cb1; F2 cb2; F3 cb3; F4 cb4; F5 cb5;
};
typedef struct Host Host;
struct Host {
    char pad0[0x84];
    Ent44 *p84;
    Ent18 *p88;
    signed char b8C;
    char pad8D[3];
    int *p90;
    int *p94;
    char *p98;
    unsigned short count;
    char pad9E[0xB4 - 0x9E];
    int xB4;
    unsigned short id;
    short padBA;
    unsigned int channels;
    void *xC0;
    unsigned short xC4;
    short padC6;
    int xC8;
    char *xCC;
    int padD0;
    F0 cb0; F1 cb1; F2 cb2; F3 cb3; F4 cb4; F5 cb5;
};
typedef struct Req Req;
struct Req { unsigned short id; void (*cb1)(void); void (*cb2)(void); Host *h; };
unsigned short func_00539528(void);
int func_0052D200(Req *, Host *);
void func_005256A8(void);
void func_005257B0(void);

int func_005237C8(Cfg *cfg, Host **out)
{
    unsigned int i;
    int err;
    Req req;
    unsigned int n;
    Host *h = 0;
    int r;
    r = func_00538BF8((void **)&h, 0xEC);
    if (r) return r;
    *out = h;
    h->xC8 = cfg->x0;
    h->count = cfg->count;
    h->xB4 = cfg->x8;
    h->cb0 = cfg->cb0;
    h->cb1 = cfg->cb1;
    h->cb2 = cfg->cb2;
    h->cb3 = cfg->cb3;
    h->cb4 = cfg->cb4;
    h->cb5 = cfg->cb5;
    h->xC4 = 1;
    func_00538BF8((void **)&h->p84, h->count * sizeof(Ent44));
    if (!h->p84) return 100;
    func_00538BF8((void **)&h->p94, h->count * sizeof(int));
    if (!h->p84) return 100;
    func_00538BF8((void **)&h->p90, h->count * sizeof(int));
    if (!h->p84) return 100;
    for (i = 0; i < h->count; i++) {
        h->p84[i].f4 = 0;
        h->p84[i].f8 = 0;
    }
    i = 0;
    do {
        while (h->id == 0) h->id = func_00539528();
        req.id = h->id;
        req.cb1 = func_005256A8;
        req.cb2 = func_005257B0;
        req.h = h;
        err = func_0052D200(&req, h);
        if (err != 0xD301) break;
        h->id = 0;
        i++;
    } while (i < 10);
    if (cfg->flag) {
        n = cfg->channels;
        if (n > 0x40) n = 0x40;
        cfg->channels = n;
        h->b8C = -1;
        h->channels = cfg->channels;
        h->xC0 = cfg->x14;
        h->xCC = cfg->x18;
        func_00538BF8((void **)&h->p88, h->channels * sizeof(Ent18));
        if (!h->p88) return 100;
        for (i = 0; i < h->channels; i++) {
            h->p88[i].f14 = h->xC0;
            func_00538BF8((void **)&h->p88[i].f0, h->count * sizeof(int));
            if (!h->p88[i].f0) return 100;
        }
        func_00538BF8((void **)&h->p98, h->count * 3u);
        if (!h->p98) return 100;
    }
    return err;
}
