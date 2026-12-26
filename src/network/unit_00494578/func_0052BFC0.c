/* Takes one incoming request and starts a peer for it (names are inferred):
   reads a small header from the message, copies the body, allocates and fills a peer, then acts on
   the peer's state. Returns 0 for an empty message, 0xD2F5 for a body that is too long, 0xD2F7 when
   no peer could be started, or a later error. Only state 0 is special, and the jump table sends every
   other value to the same code, so the case values listed besides 0 and 13 are not recoverable; a
   table needs several separate values, and 13 sets its size. */
#include "datagram_socket.h"

union U16 { unsigned short s; unsigned char b[2]; };
struct Hdr { union U16 key; unsigned short size; union U16 len; };
/* Handlers for a given word of the request. */
struct Info { int f0; PeerEventCallback onEvent; PeerDataCallback onData; void *context; };
struct Hooks {
    char pad0[0x18];
    void (*f18)(int, int, void *);
    void (*f1C)(int, int, void *);
    char pad20[0xC];
    void (*f2C)(int, int, void *);
    char pad30[0x24];
    void (*f54)(void *);
};
extern struct Hooks *D_0064B710;
extern unsigned char *func_005288B0(DatagramHeader *message);
extern DatagramPeer *func_0052AA18(DatagramSocket *socket);
extern int func_00528940(int v);
extern int func_00528770(unsigned char *p);
extern int func_005A4724(void *d, const void *s, unsigned int n);
extern int func_0053A860(TimeStamp *now);
extern int func_0052D448(MessageQueue *queue, unsigned int size);
extern int func_0052CC10(DatagramSocket *socket, DatagramPeer *peer);
extern int func_0052D390(int x, struct Info **out);
extern int func_005288E8(void);
extern int func_0052BDD8(DatagramSocket *socket, DatagramPeer *peer);

int func_0052BFC0(DatagramSocket *socket, DatagramPeer **out, DatagramHeader *message, PeerAddress from, int port)
{
    DatagramPeer *s;
    unsigned char *p;
    int status = 0;
    unsigned char *src;
    struct Info *info;
    unsigned short buf[0x28];
    struct Hdr hdr;
    char first[0x40];
    char second[0x40];

    if ((message->flags & 0x3FF) == 0) {
        return 0;
    }
    p = func_005288B0(message);
    hdr.key.b[0] = p[0];
    hdr.key.b[1] = p[1];
    hdr.key.s &= 0xF800;
    if (hdr.key.s & 0x6000) {
        hdr.size = 4;
    } else {
        hdr.size = 2;
    }
    src = p + hdr.size;
    hdr.len.b[0] = p[0];
    hdr.len.b[1] = p[1];
    hdr.len.s &= 0x7FF;
    if (hdr.len.s < 0x4D) goto copy;
    return 0xD2F5;
init:
    *out = s;
    s->sendSequence = func_00528940(0xFFFF);
    s->unorderedSequence = 0;
    s->sequence = func_00528770(p);
    s->port = port;
    s->id = message->flags & 0x3FF;
    s->remoteId = buf[4];
    s->address = from;
    func_0053A860(&s->received);
    func_0053A860(&s->sent);
    s->retryTime = 1000;
    s->average = 0;
    if (func_0052D448(&s->sendQueue, socket->queueSizes[0]) || func_0052D448(&s->receiveQueue, socket->queueSizes[1])) {
        s->state = 7;
        func_0052CC10(socket, s);
        status = 0xD2F7;
    }
    goto started;
copy:
    func_005A4724(buf, src, hdr.len.s);
    s = func_0052AA18(socket);
    if (s) goto init;
    status = 0xD2F7;
started:
    if (status) {
        return status;
    }
    switch (s->state) {
    case 0:
        info = 0;
        if (buf[3]) {
            int r = func_0052D390(buf[3], &info);
            if (r) return r;
        }
        if (info) {
            s->onEvent = info->onEvent;
            s->onData = info->onData;
            s->context = info->context;
        } else {
            PeerEventCallback onEvent = socket->onEvent;
            PeerDataCallback onData = socket->onData;
            void *context = socket->context;
            s->onEvent = onEvent;
            s->onData = onData;
            s->context = context;
        }
        if (socket->accepted == 0) {
            s->state = 8;
            break;
        }
        s->state = 10;
        if (func_005288E8() == 1) {
            D_0064B710->f54(second);
            D_0064B710->f2C(-1, s->index, second);
            D_0064B710->f1C(-1, socket->peerCount, first);
            D_0064B710->f18(-1, s->index, first);
        }
        status = func_0052BDD8(socket, s);
        if (status) {
            s->state = 2;
            func_0052CC10(socket, s);
        }
        return status;
    case 2:
    case 5:
    case 9:
    case 13:
        goto reset;
    default:
    reset:
        s->state = 2;
        status = func_0052CC10(socket, s);
        break;
    }
    return status;
}
