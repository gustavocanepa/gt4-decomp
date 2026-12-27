/* compiler: ee-gcc2.96-as2004g */
#include "datagram_socket.h"

struct Registry {
    char pad0[0x18];
    void (*bind)(int which, int handle, char *name);
    void (*name)(int which, int id, char *out);
    char pad20[0xC];
    void (*add)(int which, int handle, char *name);
    char pad30[0x24];
    void (*init)(char *name);
};

struct Info {
    PeerAddress address;
    int port;
    int option;                 /* handed to onData */
    unsigned short word10;
    PeerEventCallback onEvent;
    PeerDataCallback onData;
    void *user;
};

extern struct Registry *D_0064B710;

int func_005288E8(void);
int func_00529228(DatagramSocket *self, PeerAddress *key, int *out);
int func_005292C0(DatagramSocket *self, PeerAddress *key, int *out);
DatagramPeer *func_0052AA18(DatagramSocket *self);
int func_0052BDD8(DatagramSocket *self, DatagramPeer *c);

/* Opens a connection record for the peer described by info: rejects a peer whose port and address
   are this host's own (two lookups), allocates the record, its two buffers and random port/sequence
   numbers, copies the peer description, registers the name when the registry is active and starts
   the handshake. Names are provisional, inferred from the code. Returns 0, 2 for bad arguments,
   0xD2F2 for a null owner, 0xD305 for a connection to itself, 0xD2F7 when out of resources. */
int func_005293D0(DatagramSocket *self, struct Info *info, DatagramPeer **out) {
    PeerAddress key;
    char name[0x40];
    char entry[0x40];
    int idx;
    DatagramPeer *c;

    if (out == 0)
        return 2;
    *out = 0;
    if (self == 0)
        return 0xD2F2;
    if (info->onEvent == 0)
        return 2;
    if (info->onData == 0)
        return 2;

    D_0064B4B0->clear(&key);
    idx = 0;
    func_00529228(self, &key, &idx);
    if (info->port == idx) {
        if (D_0064B4B0->isSame(key, info->address))
            return 0xD305;
    }
    D_0064B4B0->clear(&key);
    idx = 0;
    func_005292C0(self, &key, &idx);
    if (info->port == idx) {
        if (D_0064B4B0->isSame(key, info->address))
            return 0xD305;
    }

    c = func_0052AA18(self);
    if (c == 0)
        return 0xD2F7;
    *out = c;
    c->ackCount = 0;
    if (func_0052D448(&c->sendQueue, self->queueSizes[0]) == 0 && func_0052D448(&c->receiveQueue, self->queueSizes[1]) == 0) {
        c->state = 10;
        c->sendSequence = func_00528940(0xFFFF);
        c->id = func_00528940(0x3FF);
        {
            int port = info->port;
            void *user = info->user;
            unsigned short word10 = info->word10;
            c->port = port;
            c->address = info->address;
            c->onEvent = info->onEvent;
            c->context = user;
            c->onData = info->onData;
            c->word6C = word10;
        }
        func_0053A860(&c->received);
        func_0053A860(&c->sent);
        c->retryTime = 1000;
        c->average = 0;
        c->word80 = info->option;
        if (func_005288E8() == 1) {
            D_0064B710->init(entry);
            D_0064B710->add(-1, c->index, entry);
            D_0064B710->name(-1, self->peerCount, name);
            D_0064B710->bind(-1, c->index, name);
        }
        if (func_0052BDD8(self, c) == 0)
            return 0;
    }
    c->state = 7;
    return 0xD2F7;
}
