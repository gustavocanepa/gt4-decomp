struct Event { int x0, x4, x8, xc; void *user; };
typedef void (*EventCb)(struct Event *);
typedef int (*DataCb)(void *, int);
enum NodeKind { NODE_KIND_NONE };
enum DestKind { DEST_0, DEST_1, DEST_2 };
struct Node {
    char p0[0x100]; enum NodeKind kind; int x104; char p108[0x1c];
    EventCb cb; void *user; EventCb cb2; void *user2; DataCb rx; void *rx_user; DataCb tx; void *tx_user;
    int state, x148, x14c, x150, x154; enum DestKind x158; int x15c, x160;
    void *handle;
};
struct Info { int x0; int mode; int x8; int xc; int x10; int x14; };
struct In {
    int valid; int x4; char p8[0x9c];
    EventCb cb; void *user; EventCb cb2; void *user2; DataCb rx; void *rx_user; DataCb tx; void *tx_user;
    int xc4, xc8; struct Info info; char pe4[0x50]; int x134;
};
struct Addr { char b[8]; };
struct Entry { int kind; char addr[0x10]; int x14; };
struct Dest { enum DestKind kind; struct Entry e[2]; };
struct Cfg { struct Addr a; struct Addr b; int x10; int x14; };
struct Out { int x0; int err; struct Node *node; };
struct Api { int x0; int (*start)(struct Node *, int, const struct Info *); void (*stop)(struct Node *); char pc[0x50]; int x5c; };
struct Api2 { char p0[0x44]; void (*setup)(struct Node *, int); };
struct Api3 { char p0[0x34]; int (*open)(void *, struct Cfg *, void (*)(void)); };
struct Api4 { char p0[0x80]; void (*copy)(void *, const void *); };
struct Settings { char p0[0x6c]; int x6c; };
extern struct Settings *D_0064B47C;
extern struct Api *D_0064B4AC;
extern struct Api4 *D_0064B4B0;
extern struct Api2 *D_0064B4B4;
extern struct Api3 *D_0064B4B8;
extern int func_00535B50(int, struct Node **);
extern int func_00532EA0(struct Node *, int, int, int, int, int, int);
extern int func_005316D0(int, int);
extern unsigned func_00531CA8(void);
extern int func_00535298(void);
extern void func_005365F0(void);
extern void *func_005A48D8(void *, int, unsigned);

int func_00533CE8(const struct In *a, const struct Dest *d, struct Out *out) {
    struct Cfg cfg;
    struct Event ev;
    struct Addr tmp;
    struct Node *p = 0;
    int err;
    int r;
    const struct Info *info;
    const struct Entry *e;
    unsigned i;
    unsigned end;
    if (!out) return 0x17;
    out->err = 3;
    err = 1;
    out->x0 = err;
    if (!a) {
        out->err = 0x17;
        return 0x17;
    }
    if (!d) {
        out->err = 0x17;
        return 0x17;
    }
    if (!a->valid) {
        out->err = 0x26;
        return 0x26;
    }
    if (a->x4 <= 0) {
        out->err = 0x17;
        return 0x17;
    }
    if (d->kind != 2) {
        out->err = 0x17;
        return 0x17;
    }
    r = func_00535B50(0, &p);
    out->err = r;
    if (r || !p) return r;
    info = &a->info;
    if (D_0064B4AC && info->mode == 1)
        out->err = func_00532EA0(p, 0, a->x4, info->mode, info->x8, info->x14, D_0064B4AC->x5c);
    else
        out->err = func_00532EA0(p, 0, a->x4, 0, 0, 0, 0);
    r = out->err;
    if (r || !p->handle) return r;
    if (D_0064B4B4) D_0064B4B4->setup(p, 0x100);
    p->x148 = 1;
    p->x150 = a->x4;
    p->x104 = 0x100;
    p->kind = NODE_KIND_NONE;
    p->x154 = a->x134;
    p->x158 = d->kind;
    p->cb = a->cb;
    p->user = a->user;
    p->cb2 = a->cb2;
    p->user2 = a->user2;
    out->node = p;
    p->rx = a->rx;
    p->rx_user = a->rx_user;
    p->tx = a->tx;
    p->tx_user = a->tx_user;
    err = func_005316D0(a->xc4, a->xc8);
    if (!err) {
        if (a->info.mode == 1) err = D_0064B4AC->start(p, a->x4, info);
    }
    if (err) {
        if (D_0064B4AC) D_0064B4AC->stop(p);
        p->state = 3;
        if (p->cb) {
            func_005A48D8(&ev, 0, sizeof(ev));
            ev.x0 = 0;
            ev.x4 = 3;
            ev.x8 = 1;
            ev.xc = 3;
            ev.user = p->user;
            p->cb(&ev);
        }
        out->err = err;
        if (err) return err;
    }
    p->state = 2;
    func_005A48D8(&cfg, 0, sizeof(cfg));
    e = d->e;
    for (i = 0; i < 2; i++, e++) {
        D_0064B4B0->copy(&tmp, e->addr);
        if (e->kind == 2) {
            cfg.a = tmp;
            cfg.x10 = e->x14;
        }
        if (e->kind == 1) {
            cfg.b = tmp;
            cfg.x14 = e->x14;
        }
    }
    if (cfg.x10 == 0) cfg.x10 = D_0064B47C->x6c;
    if (cfg.x14 == 0) cfg.x14 = D_0064B47C->x6c;
    if (D_0064B4B8->open(p->handle, &cfg, func_005365F0)) return 0x25;
    if (!a->cb) {
        end = func_00531CA8() + 30000;
        while (p->state == 2) {
            if (end < func_00531CA8()) {
                out->err = 0xe;
                p->state = 0;
                return 0xe;
            }
            func_00535298();
        }
        if (p->x104 == 0x100 || p->state == 3) {
            out->err = 3;
            return 3;
        }
    }
    out->err = 0;
    return 0;
}
