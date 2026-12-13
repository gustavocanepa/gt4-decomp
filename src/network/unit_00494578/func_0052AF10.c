/* compiler: ee-gcc2.96-as2004 */
/* Builds and sends a connection's outgoing packet: a header, the pending-ack list, then each queued
 * item that is new or due for retransmission (timers through func_0053A890), gathered into an
 * eight-entry iov. IOV_ADD is a plain multi-statement macro (the length argument is evaluated
 * inside the count check, as in the original; an inline function evaluates it first). The queue
 * walk advances `n` on the not-yet-due path and at the end of the loop body, which reproduces the
 * original's register choice for `n` and `pkt`. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct Key8 { u64 v; } __attribute__((packed)) Key8;

typedef struct Hdr { u16 v; } Hdr;

typedef struct Part { void *ptr; int len; } Part;
typedef struct Iov { Part part[8]; u32 total; int count; } Iov;
typedef struct Entry { void *value; int aux; } Entry;
typedef struct Table { Entry entries[8]; int capacity, count; } Table;

typedef struct Item {
    u8 tries;
    char pad1[3];
    char timer[8];
    u16 flags;
    char padE[2];
    u8 data[1];
} Item;

typedef struct Node {
    int size;
    struct Node *next;
    Item item;
} Node;

typedef struct Pending { u16 count; u16 data[1]; } Pending;

typedef struct Conn {
    int state;
    int pad4;
    Key8 key;
    int id;
    char buf14[0x18];
    char buf2C[0x18];
    char timer44[8];
    char timer4C[8];
    char timer54[8];
    u16 ack;
    char pad5E[6];
    int retries;
    int retryMs;
    u16 port;
    u16 localPort;
    char pad70[0xC];
    int unacked;
    char pad80[4];
    int handle;
    char pad88[0xC];
    Pending pending;
} Conn;

typedef struct Obj {
    int handle;
    char pad4[0x5C];
    u32 timeout;
} Obj;

typedef struct Api {
    char pad0[0x28];
    int (*send)(int handle, u64 key, int id, Iov *iov, int *sent);
} Api;

typedef struct Registry {
    char pad0[0x3C];
    int (*wrap)(int which, int handle, void *data, int len);
} Registry;

extern Api *D_0064B4B0;
extern Registry *D_0064B710;

int func_005288E8(void);
u16 func_00528770(u8 *p);
int func_0052ADB8(Node *n, int *aux);
int func_0052AE68(Node *n, int aux);
void func_0052B488(char *buf, Table *t);
Node *func_0052DD60(char *buf);
void func_0053A860(char *timer);
void func_0053A878(char *timer);
int func_0053A890(char *timer, u32 *elapsed);

static inline Item *itemOf(Node *n) {
    if (n != 0 && n->size != 0)
        return n != 0 ? &n->item : 0;
    return 0;
}

static inline void iovAdd(Iov *v, void *p, int l) {
    int i = v->count;
    if (i < 8) {
        v->part[i].len = l;
        v->part[i].ptr = p;
        v->total += l;
        v->count++;
    }
}

#define IOV_ADD(V, P, L) do { int i_ = (V)->count; \
    if (i_ < 8) { \
        (V)->part[i_].ptr = (P); \
        (V)->part[i_].len = (L); \
        (V)->total += (L); \
        (V)->count++; \
    } } while (0)

#define GET_KIND(p, k) { ((u8 *)(k))[0] = (p)[0]; ((u8 *)(k))[1] = (p)[1]; *(k) &= 0xF800; }
#define GET_LEN(p, l) { ((u8 *)(l))[0] = (p)[0]; ((u8 *)(l))[1] = (p)[1]; *(l) &= 0x7FF; }
#define GET_SIZE(k, s) { if ((k) & 0x6000) *(s) = 4; else *(s) = 2; }

int func_0052AF10(Obj *o, Conn *c) {
    Iov iov;
    Table table;
    u16 kind;
    u16 size;
    u16 len;
    u16 kind2;
    u16 size2;
    u32 now;
    Hdr hdr;
    u32 elapsed;
    int aux;
    int sent;
    char *timer;
    Node *n;
    Pending *pend;
    Item *it;
    u8 *pkt;
    u8 *payload;
    int total;
    int resend;
    int r;

    len = 0;
    aux = 0;
    sent = 0;
    timer = c->timer4C;
    hdr.v = c->localPort & 0x3FF;
    table.count = 0;
    table.capacity = 0;
    func_0053A890(timer, &now);
    if (o->timeout >= now && c->unacked == 0)
        return 0;

    pend = &c->pending;
    n = func_0052DD60(c->buf14);
    if (pend->count != 0)
        hdr.v |= 0x4000;
    it = itemOf(n);
    if (it != 0)
        hdr.v |= it->flags;
    iov.count = 0;
    iov.total = 0;
    iovAdd(&iov, &hdr, 2);
    if (pend->count != 0)
        IOV_ADD(&iov, pend, c->pending.count * 2 + 2);

    while (n != 0) {
        it = itemOf(n);
        if (it != 0) {
            resend = 0;
            if (it->tries != 0) {
                resend = 1;
                func_0053A890(it->timer, &elapsed);
                if (c->retryMs * it->tries >= elapsed) {
                    n = n->next;
                    continue;
                }
            }
            pkt = n != 0 ? n->item.data : (u8 *)0x10;
            GET_KIND(pkt, &kind);
            GET_SIZE(kind, &size);
            payload = pkt + size;
            GET_LEN(pkt, &len);
            GET_KIND(pkt, &kind2);
            GET_SIZE(kind2, &size2);
            func_0052ADB8(n, &aux);
            if ((*(u16 *)pkt & 0x8000) && aux == 0) {
                if (func_005288E8() == 1) {
                    if (it->flags & 0x800)
                        aux = D_0064B710->wrap(-1, 0xFFFD, payload + 0xC, len - 0xC);
                    else if (len != 0)
                        aux = D_0064B710->wrap(-1, c->handle, payload, len);
                    if (aux != 0)
                        func_0052AE68(n, aux);
                }
            }
            total = size2 + len;
            if (aux != 0)
                total += 4;
            if (iov.count >= 8 || !(it->flags & 0x8000) || iov.total + total >= 0x5A8) {
                r = D_0064B4B0->send(o->handle, c->key.v, c->id, &iov, &sent);
                if (r != 0)
                    return r;
                c->pending.count = 0;
                func_0052B488(c->buf14, &table);
                hdr.v = c->localPort & 0x3FF;
                iov.count = 0;
                iov.total = 0;
                hdr.v |= it->flags;
                iovAdd(&iov, &hdr, 2);
                iovAdd(&iov, pkt, total);
            } else {
                iovAdd(&iov, pkt, total);
            }
            if (*(u16 *)pkt & 0x4000) {
                if (func_00528770(pkt) == c->ack) {
                    if (resend)
                        c->ack = 0;
                    else
                        func_0053A860(c->timer54);
                }
            }
            if (*(u16 *)pkt & 0x4000) {
                func_0053A860(it->timer);
                if (it->tries == 0)
                    it->tries = 2;
                else
                    it->tries++;
            } else {
                int i = table.count;
                if (i < 8) {
                    table.entries[i].aux = 1;
                    table.entries[i].value = n;
                    table.capacity++;
                    table.count++;
                }
            }
            if (!resend && (*(u16 *)pkt & 0x1000))
                c->unacked--;
            func_0053A878(timer);
        }
        n = n->next;
    }

    if (iov.count >= 2) {
        r = D_0064B4B0->send(o->handle, c->key.v, c->id, &iov, &sent);
        func_0052B488(c->buf14, &table);
        c->pending.count = 0;
        if (r != 0)
            return r;
    }
    return 0;
}
