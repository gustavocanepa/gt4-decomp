/* compiler: ee-gcc2.96-as2004 */
/* NOT MATCHING: 2 of 308 instructions differ. Not part of the build. */
/* D308 ruling: as written it stores src.b before src.a (non-sequential); the strict sequential
 * form (src.a = 1; src.b = D_0064B47C->a) is 32 of 308: work/r405/clean_00530630_32.c. */
/* D95: from the C match in upstream PR #133 (a306cea92), without its single-use temp `ga`
 * (`ga = D_0064B47C->a; src.a = 1; src.b = ga;`; written plainly in that order it is 32 of 308).
 * Storing src.b before src.a gives 2: retail stores src.a (sw $a1, 0x380) before src.b
 * (sw $a0, 0x384) but loads D_0064B47C->a first. The oracle certifies 4 scheduler picks
 * (dependents-list order) for this compile; moving the other source lines it names (src.block,
 * src.v) makes it worse (96-229). `base` (the packet start, used three times) is load-bearing: 291 without it. */
/* Builds the 0x1A reply packet for a request packet: walks the incoming 0x8001 (peer pair ->
 * 0x70-byte source record) and 0x8002 (payload) entries, lets the optional handler fill a reply,
 * appends it, stores the total length in the first two bytes and sends it. C, like its network
 * neighbours: the peer id is a packed u64 (unaligned load with a non-zero alias set), and Pair and
 * Reply are plain 4-aligned structs zeroed with one 8-byte store. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef struct Key8 { u64 v; } __attribute__((packed)) Key8;
typedef struct Id { int a, b; } Id;
typedef struct Block { int a[19]; } Block;
typedef struct Pair { int a, b; } Pair;
typedef struct Request { int a, b, len; void *buf; int data; } Request;
typedef struct Reply { int len; void *ptr; } Reply;
typedef struct Source { int a, b; int h1; int h2; unsigned packed; Block block; int v; Id handle; int tail; } Source;
typedef struct Conn { char p0[0x100]; Id *id; char p1[0x4c]; int v150; } Conn;
typedef struct Config { int a; Block block; char p[0x10]; Key8 id; int p2; int tail; } Config;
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
int func_00531F40(int, u64, int, int, int, u8 *);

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
            src.b = D_0064B47C->a;
            src.a = 1;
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
    func_00531F40(0, D_0064B47C->id.v, 0, 0x1A, total, base);
    return *(u16 *)packet;
}
