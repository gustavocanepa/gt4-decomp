/* compiler: ee-gcc2.96-as2004 */
/* Answers a request packet with a 0x1A packet. Walks the incoming entries: 0x8001 holds the peer
 * pair and is answered with a 0x70-byte source record built from the config and the current (or a
 * newly obtained) connection; 0x8002 holds a payload that is handed to the request. The optional
 * reply handler may then fill a reply, which is appended as a 0x8002 entry (at most 300 bytes).
 * The total length goes into the packet's first two bytes and the packet is sent. Returns the
 * length of the request packet. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct Id { int a, b; } Id;
typedef struct Block { int a[19]; } Block;
typedef struct Pair { int a, b; } Pair;
typedef struct EntryHeader { u16 type, len; } EntryHeader;
typedef struct Packet { u16 length; u8 data[0x1FE]; } Packet;
typedef struct Request { int a, b, len; void *buf; int data; } Request;
typedef struct Reply { int len; void *ptr; } Reply;
typedef struct Source {
    int a, b;
    int h1, h2;
    unsigned packed;
    Block block;
    int v;
    Id handle;
    int tail;
} Source;
typedef struct WireSource { Source value; } __attribute__((packed)) WireSource;
typedef struct Conn { char p0[0x100]; Id *id; char p104[0x4C]; int v150; } Conn;
typedef struct Config { int a; Block block; char p50[0x10]; Id id; int p68; int tail; } Config;

extern Config *D_0064B47C;
extern int (*D_0064B498)(Request *, Reply *);
extern int D_0064B49C;
extern Conn *D_0064B4A0;
extern int D_0064B4A4;

void *memcpy(void *, const void *, unsigned);
void *memset(void *, int, unsigned);
int func_00535F28(int, int *);
int func_00538F98(u8 *, u16 *);
int func_00538F70(u8 *, int);
void func_00530F98(Id *);
Conn *func_00535A18(int);
int func_00531D40(int *, Conn *);
int func_00531F40(int, Id, unsigned int, unsigned int, int, void *);

int func_00530630(int a, int b, int c, Packet *packet)
{
    Packet out;
    u8 buf[0x130];
    Request req;
    Reply rep;
    EntryHeader entry;
    Pair peer;
    Source src;
    Id handle;
    int flag;
    Packet *reply = &out;
    u8 *o = (u8 *)reply;
    u8 *p;
    Conn *conn;
    int group;
    u16 n;
    u16 total;

    flag = 0;
    memset(&req, 0, sizeof(req));
    memset(&rep, 0, sizeof(rep));
    if (func_00535F28(0, &flag))
        return packet->length;
    if (D_0064B4A0 == 0 && flag == 0)
        return packet->length;

    p = packet->data;
    o += sizeof(reply->length);
    while (p - (u8 *)packet < packet->length) {
        func_00538F98(p, &entry.type);
        p += 2;
        func_00538F98(p, &entry.len);
        p += 2;
        switch (entry.type) {
        case 0x8001:
            memset(&peer, 0, sizeof(peer));
            n = sizeof(peer);
            if (entry.len < sizeof(peer))
                n = entry.len;
            memcpy(&peer, p, n);
            p += n;
            if (n < entry.len)
                p += entry.len - n;
            req.a = peer.a;
            req.b = peer.b;

            memset(&src, 0, sizeof(src));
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
                func_00530F98(&handle);
                src.handle = handle;
                src.tail = D_0064B47C->tail;
                conn = func_00535A18(0);
                if (conn == 0)
                    return packet->length;
            }
            func_00531D40(&src.h1, conn);
            src.h2 = conn->v150;

            func_00538F70(o, 0x8001);
            o += 2;
            func_00538F70(o, sizeof(src));
            o += 2;
            ((WireSource *)o)->value = src;
            o += sizeof(src);
            break;
        case 0x8002:
            memcpy(buf, p, entry.len);
            req.len = entry.len;
            req.buf = buf;
            p += entry.len;
            break;
        }
    }

    if (D_0064B498) {
        req.data = D_0064B49C;
        if (D_0064B498(&req, &rep) == 0)
            return packet->length;
        if (rep.len > 0) {
            if (rep.len > 300)
                return packet->length;
            func_00538F70(o, 0x8002);
            o += 2;
            func_00538F70(o, (u16)rep.len);
            o += 2;
            memcpy(o, rep.ptr, rep.len);
            o += rep.len;
        }
    }

    total = o - (u8 *)reply;
    reply->length = total;
    func_00531F40(0, D_0064B47C->id, 0, 0x1A, total, reply);
    return packet->length;
}
