/* compiler: ee-gcc2.96-as2004 */
/* Sends a request as a 0x19 packet. Rejects a request without a callback (0x17), of a kind other
 * than 1 (0x26) or with more than 300 bytes of data (0x17), and returns the library's own error if
 * it is not ready. The request's filter flags, id, user pointer and callback are kept in
 * D_0064B488, where func_00530B00 finds them when an answer arrives. The destination address comes
 * from the library; 0x23 is returned when that address is null. The packet holds
 * its total length, a 0x8001 entry with the {id, kind} pair and, when the request has data, a
 * 0x8002 entry with that data. Returns the result of sending the packet. */
#include "peer_message.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct Answer Answer;
typedef struct Peer { int id, kind; } Peer;
typedef struct WirePeer { Peer value; } __attribute__((packed)) WirePeer;
typedef struct Request {
    int kind, id, flags, len;
    void *data;
    void (*callback)(Answer *);
    void *user;
} Request;
typedef struct Pending {
    int flags, id;
    void (*callback)(Answer *);
    void *user;
} Pending;

extern Pending D_0064B488;
extern u8 D_00868190[];

void *memcpy(void *, const void *, unsigned);
void *memset(void *, int, unsigned);
int func_00532D98(void);
int func_00535780(unsigned int);
int func_00538F70(u8 *, unsigned int);

int func_005303F0(Request *req)
{
    Peer peer;
    PeerAddress to;
    u8 *packet;
    u8 *o;
    u16 total;
    int kind;
    int r;

    if (req->callback == 0)
        return 0x17;
    kind = req->kind;
    if (kind != 1)
        return 0x26;
    if (req->len > 300)
        return 0x17;
    r = func_00532D98();
    if (r)
        return r;

    D_0064B488.flags = req->flags;
    D_0064B488.id = req->id;
    D_0064B488.user = req->user;
    D_0064B488.callback = req->callback;

    memset(&peer, 0, sizeof(peer));
    packet = D_00868190;
    r = func_00535780(D_0064B4B0->querySecond(&to));
    if (r)
        return r;
    if (isNullPeerAddress(&to))
        return 0x23;

    o = packet + 2;
    func_00538F70(o, 0x8001);
    o += 2;
    func_00538F70(o, sizeof(peer));
    o += 2;
    peer.id = req->id;
    peer.kind = kind;
    ((WirePeer *)o)->value = peer;
    o += sizeof(peer);

    if (req->len > 0) {
        func_00538F70(o, 0x8002);
        o += 2;
        func_00538F70(o, (u16)req->len);
        o += 2;
        memcpy(o, req->data, req->len);
        o += req->len;
    }

    total = o - packet;
    *(u16 *)packet = total;
    return func_00531F40(0, to, 0, 0x19, total, packet);
}
