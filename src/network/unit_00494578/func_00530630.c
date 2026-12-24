/* compiler: ee-gcc2.96-as2004 */
/* `group` holds D_0064B47C->a, read before the source record's first field store, as the original
 * loads it (D369 ruling: a named value local, not an alias). */
/* Builds the 0x1A reply packet for a request packet: walks the incoming 0x8001 (peer pair ->
 * 0x70-byte source record) and 0x8002 (payload) entries, lets the optional handler fill a reply,
 * appends it, stores the total length in the first two bytes and sends it. C, like its network
 * neighbours: the peer id is a packed u64 (unaligned load with a non-zero alias set), and Pair and
 * Reply are plain 4-aligned structs zeroed with one 8-byte store. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef struct Key8 { u64 v; } __attribute__((packed)) Key8;
typedef struct Id { unsigned int lo, hi; } Id;
typedef struct Block { int a[19]; } Block;
typedef struct Pair { int a, b; } Pair;
typedef struct Request { int a, b, len; void *buf; int data; } Request;
typedef struct Reply { int len; void *ptr; } Reply;
typedef struct Source { int a, b; int h1; int h2; unsigned packed; Block block; int v; Id handle; int tail; } Source;
typedef struct Conn { char p0[0x100]; Id *id; char p1[0x4c]; int v150; } Conn;
typedef struct Config { int a; Block block; char p[0x10]; Id id; int p2; int tail; } Config;
extern Config *D_0064B47C;
extern int (*D_0064B498)(Request *, Reply *);
extern int D_0064B49C;
extern Conn *D_0064B4A0;
extern int D_0064B4A4;
int func_00535F28(int, int *);
int func_00538F98(u8 *, u16 *);
int func_00538F70(u8 *, int);
void *func_005A4724(void *, const void *, unsigned);
void *func_005A48D8(void *, int, unsigned);
void func_00530F98(Id *);
Conn *func_00535A18(int);
int func_00531D40(int *, Conn *);
int func_00531F40(int c, Id id, unsigned int type, unsigned int sub, int len, void *data);

int func_00530630(int a, int b, int c, u8 *packet)
{
    u8 out[0x200];
    u8 buf[0x130];
    Request req;
    Reply rep;
    struct { u16 type, len; } hd;
    Pair pr;
    Source src;
    Id h;
    int flag;
    int group;
    u8 *base = out;
    u8 *o = out;
    u8 *p;
    u16 n;
    Conn *conn;
    u16 total;

    flag = 0;
    func_005A48D8(&req, 0, 0x14);
    *(u64 *)&rep = 0;
    if (func_00535F28(0, &flag))
        return *(u16 *)packet;
    if (D_0064B4A0 == 0 && flag == 0)
        return *(u16 *)packet;
    p = packet + 2;
    o += 2;
    while (p - packet < *(u16 *)packet) {
        func_00538F98(p, &hd.type);
        p += 2;
        func_00538F98(p, &hd.len);
        p += 2;
        switch (hd.type) {
        case 0x8001:
            *(u64 *)&pr = 0;
            n = 8;
            if (hd.len < 8U)
                n = hd.len;
            func_005A4724(&pr, p, n);
            p += n;
            if (n < hd.len)
                p += hd.len - n;
            req.a = pr.a;
            req.b = pr.b;
            func_005A48D8(&src, 0, 0x70);
            group = D_0064B47C->a;
            src.a = 1;
            src.b = group;
            src.packed = 0x208008C;
            src.block = D_0064B47C->block;
            src.v = 2;
            if (D_0064B4A0) {
                src.handle = *D_0064B4A0->id;
                src.tail = D_0064B4A4;
                conn = D_0064B4A0;
            } else {
                func_00530F98(&h);
                src.handle = h;
                src.tail = D_0064B47C->tail;
                conn = func_00535A18(0);
                if (conn == 0)
                    return *(u16 *)packet;
            }
            func_00531D40(&src.h1, conn);
            src.h2 = conn->v150;
            func_00538F70(o, 0x8001);
            o += 2;
            func_00538F70(o, 0x70);
            o += 2;
            *(Source *)o = src;
            o += 0x70;
            break;
        case 0x8002:
            func_005A4724(buf, p, hd.len);
            req.len = hd.len;
            req.buf = buf;
            p += hd.len;
            break;
        }
    }
    if (D_0064B498) {
        req.data = D_0064B49C;
        if (D_0064B498(&req, &rep) == 0)
            return *(u16 *)packet;
        if (rep.len > 0) {
            if (rep.len > 300)
                return *(u16 *)packet;
            func_00538F70(o, 0x8002);
            o += 2;
            func_00538F70(o, (u16)rep.len);
            o += 2;
            func_005A4724(o, rep.ptr, rep.len);
            o += rep.len;
        }
    }
    total = o - base;
    *(u16 *)base = total;
    func_00531F40(0, D_0064B47C->id, 0, 0x1A, total, base);
    return *(u16 *)packet;
}
