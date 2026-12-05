/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * func_005024B0: the network input-sync thread's main loop (inferred).
 *
 * Each pass runs the pending-request hook, waits for the sync event and stops once
 * `quit` is set. On the host it broadcasts the locally queued inputs to every peer
 * (local peers get them through their input queue; remote peers through their
 * connection, retrying every 0.5 s while marking the object as waiting), then
 * gathers one input per peer from the socket, assembles a frame once every peer
 * has one, sends the oldest frame to the clients (5 s timeout each) and collects
 * their acknowledgements. On a client it receives frames from the host, unpacks
 * them into the received-frame queue and sends one acknowledgement back.
 */
#include "types.h"

extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void *memset(void *, int, unsigned int);

struct Mutex { int sema; };
extern "C" void func_00576788(Mutex *m);
extern "C" void func_005767C0(Mutex *m);
struct MutexLock {
    Mutex *const m;
    MutexLock(Mutex *mutex) : m(mutex) { func_00576788(mutex); }
    ~MutexLock() { func_005767C0(m); }
};

struct IntrSection { s32 depth; s32 enabled; };
extern "C" void func_00576100(IntrSection *s);
extern "C" void func_00576140(IntrSection *s);
struct IntrLock {
    IntrSection *const s;
    IntrLock(IntrSection *section) : s(section) { func_00576100(section); }
    ~IntrLock() { func_00576140(s); }
};

struct Input { s32 frame; char data[0x7C]; };
struct Frame { s32 frame; Input inputs[16]; };

struct InputQueue; struct FrameQueue; struct AckQueue;
extern "C" void func_0060F378(InputQueue *q, s32 n);
extern "C" void func_0060F3C8(InputQueue *q, s32 n);
extern "C" void func_0060F3F0(FrameQueue *q, s32 n);
extern "C" void func_005F3268(FrameQueue *q, s32 n);
extern "C" void func_0060F3A0(AckQueue *q, s32 n);
extern "C" void func_005F3290(AckQueue *q, s32 n);
struct InputQueue {
    u32 write; u32 read; s32 count; Input entries[8]; s32 pad; IntrSection cs;
    Input &front() { return entries[read]; }
    s32 capacity() { return 8; }
    s32 space() { return capacity() - count; }
    Input &back() { return entries[write]; }
    void push(const Input &in) { IntrLock intr(&cs); back() = in; func_0060F378(this, 1); }
    void pop(s32 n) { IntrLock intr(&cs); if (n > 0) func_0060F3C8(this, n); }
    void pop(Input &out) { IntrLock intr(&cs); out = front(); func_0060F3C8(this, 1); }
};
struct FrameQueue {
    u32 write; u32 read; s32 count; Frame entries[4]; s32 pad; IntrSection cs;
    Frame &back() { return entries[write]; }
    s32 capacity() { return 4; }
    s32 space() { return capacity() - count; }
    Frame &front() { return entries[read]; }
    void commit(const s32 &n) { IntrLock intr(&cs); func_0060F3F0(this, n); }
    void push(const Frame &f) { IntrLock intr(&cs); back() = f; func_0060F3F0(this, 1); }
    void pop(const s32 &n) { IntrLock intr(&cs); func_005F3268(this, n); }
};
struct AckQueue {
    u32 write; u32 read; s32 count; s32 entries[16]; s32 pad; IntrSection cs;
    s32 capacity() { return 16; }
    s32 space() { return capacity() - count; }
    void commit(const s32 &n) { IntrLock intr(&cs); func_0060F3A0(this, n); }
    void pop(const s32 &n) { IntrLock intr(&cs); func_005F3290(this, n); }
};

struct Connection { s32 semaphore; void *inner; };
extern "C" s32 func_005043F0(Connection *c, void *data, s32 size);

struct PeerData {
    char pad0[0xC];
    Connection conn;
    char pad14[0x30 - 0x14];
    s32 id;
    s32 index;
    char pad38[4];
    s32 channel;
    char pad40[4];
    s32 local;
    s32 send(void *data, s32 size) { return func_005043F0(&conn, data, size); }
};
struct Peer : PeerData {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void notify();
};

struct Node { Peer *peer; s32 unk4; Node *next; };
struct List {
    Node *head; s32 unk4; s32 unk8;
    Node *first() { return head; }
};

struct Socket { char pad[0x40]; s32 mode; };
extern "C" void func_00501180(Socket *s);
extern "C" s32 func_00501210(Socket *s, s32 id, void *buf, s32 size);

struct Event { char pad[0x30]; };
extern "C" void func_00574EB0(Event *e);
extern "C" void func_00574E78(Event *e);

extern "C" long func_00578560();
extern "C" void func_00578B10(s32 usec);
inline void sleepFor(const s32 &usec) { func_00578B10(usec); }

struct Sync {
    char pad0[8];
    Mutex mutex;
    char padC[0x38 - 0xC];
    Event event;
    char pad68[0x9C - 0x68];
    s32 packetSize;
    s32 frameSize;
    u32 minQueued;
    char padA8[4];
    s32 frameNo;
    char padB0[0xB8 - 0xB0];
    Socket socket;
    char padFC[0x1E4 - 0xFC];
    List peers;
    List clients;
    Node *server;
    s32 numPlayers;
    s32 allEmpty;
    char pad208[4];
    s32 quit;
    s32 waiting;
    char pad214[4];
    InputQueue sendQueue;
    void startWaiting(Peer *peer) { waiting = 1; peer->notify(); }
    void stopWaiting(Peer *peer) { waiting = 0; peer->notify(); }
    s32 quitting() { return quit; }
    InputQueue peerQueues[16];
    FrameQueue frames;
    FrameQueue received;
    AckQueue acks;
};

extern "C" void func_00502FA8(Sync *self);

extern "C" void func_005024B0(Sync *self)
{
    s32 host;
    Socket *socket = &self->socket;
    host = socket->mode == 0;

    while (func_00502FA8(self), func_00574EB0(&self->event), func_00574E78(&self->event), !self->quit) {
        if (host) {
            InputQueue *sendQueue = &self->sendQueue;
            s32 more;
            do {
                more = sendQueue->count >= 2;
                if (sendQueue->count > 0) {
                    s32 ok = 1;
                    {
                        MutexLock lock(&self->mutex);
                        Input *in = &sendQueue->front();
                        for (Node *node = self->peers.first(); node != 0; node = node->next) {
                            Peer *peer = node->peer;
                            if (peer->local) {
                                self->peerQueues[peer->index].push(*in);
                            } else {
                                while (!peer->send(in, self->packetSize)) {
                                    self->startWaiting(peer);
                                    sleepFor(500000);
                                    if (self->quitting()) {
                                        ok = 0;
                                        break;
                                    }
                                }
                                if (!ok)
                                    break;
                                self->stopWaiting(peer);
                            }
                        }
                    }
                    if (!ok)
                        break;
                    sendQueue->pop(1);
                }
            } while (more);

            s32 allReady = 1;
            s32 allEmpty = 1;
            func_00501180(socket);
            u32 minQueued = 8;
            {
                MutexLock lock(&self->mutex);
                s32 anyRemote = 0;
                for (Node *node = self->peers.first(); node != 0; node = node->next) {
                    Peer *peer = node->peer;
                    InputQueue *q = &self->peerQueues[peer->index];
                    if (!peer->local) {
                        anyRemote = 1;
                        while (q->space() != 0) {
                            Input in;
                            if (func_00501210(socket, peer->id, &in, self->packetSize) <= 0)
                                break;
                            if (in.frame != 0)
                                q->push(in);
                        }
                        u32 count = q->count;
                        if (count < minQueued)
                            minQueued = count;
                    }
                    if (q->count == 0)
                        allReady = 0;
                    else
                        allEmpty = 0;
                }
                if (!anyRemote)
                    minQueued = 0;
                self->minQueued = minQueued;

                if (allReady) {
                    FrameQueue *frames = &self->frames;
                    Frame *frame = &frames->back();
                    frame->frame = self->frameNo;
                    for (Node *node = self->peers.first(); node != 0; node = node->next) {
                        s32 index = node->peer->index;
                        InputQueue *q = &self->peerQueues[index];
                        q->pop(frame->inputs[index]);
                        if (q->count != 0)
                            allEmpty = 0;
                    }
                    frames->commit(1);
                    s32 next = self->frameNo + 1;
                    if (next == 0)
                        next = 1;
                    self->frameNo = next;
                }
                self->allEmpty = allEmpty;
            }

            FrameQueue *frames = &self->frames;
            FrameQueue *received = &self->received;
            if (frames->count != 0 && received->space() != 0) {
                Frame *frame = &frames->front();
                const char *src = (const char *)frame;
                s32 frameSize = self->frameSize;
                received->push(*frame);
                char packet[0x804];
                char *buf = packet;
                memcpy(buf, src, 4);
                char *dst = buf + 4;
                s32 size = self->packetSize - 4;
                for (s32 i = 0; i < self->numPlayers; i++) {
                    memcpy(dst, frame->inputs[i].data, size);
                    dst += size;
                }
                frames->pop(1);
                MutexLock lock(&self->mutex);
                for (Node *node = self->clients.first(); node != 0; node = node->next) {
                    Peer *peer = node->peer;
                    long start = func_00578560();
                    s32 ok = 1;
                    while (!peer->send(buf, frameSize)) {
                        if (func_00578560() - start >= 5000000) {
                            ok = 0;
                            break;
                        }
                        self->waiting = 1;
                        peer->notify();
                        sleepFor(500000);
                        if (!self->quit)
                            continue;
                        ok = 0;
                        break;
                    }
                    if (!ok)
                        break;
                    self->waiting = 0;
                }
            }

            AckQueue *acks = &self->acks;
            if (acks->space() != 0) {
                MutexLock lock(&self->mutex);
                for (Node *node = self->clients.first(); node != 0; node = node->next) {
                    Peer *peer = node->peer;
                    if (peer->channel < 0)
                        continue;
                    if (func_00501210(socket, peer->id, &acks->entries[acks->write], 4) <= 0)
                        continue;
                    acks->commit(1);
                    if (acks->space() == 0)
                        break;
                }
            }
        } else {
            FrameQueue *received = &self->received;
            func_00501180(socket);
            char packet[0x804];
            while (received->space() != 0 && func_00501210(socket, 0, packet, self->frameSize) > 0) {
                s32 size = self->packetSize - 4;
                Frame *frame = &received->back();
                memset(frame, 0, sizeof(Frame));
                char *src = packet;
                memcpy(&frame->frame, src, 4);
                src += 4;
                for (s32 i = 0; i < self->numPlayers; i++) {
                    frame->inputs[i].frame = frame->frame;
                    memcpy(frame->inputs[i].data, src, size);
                    src += size;
                }
                received->commit(1);
                s32 next = self->frameNo + 1;
                if (next == 0)
                    next = 1;
                self->frameNo = next;
            }

            AckQueue *acks = &self->acks;
            s32 ok = 1;
            if (acks->count != 0) {
                s32 *ack = &acks->entries[acks->read];
                Node *node = self->server;
                if (node != 0) {
                    Peer *peer = node->peer;
                    ok = peer->send(ack, 4);
                    if (!ok)
                        peer->notify();
                }
                if (ok)
                    acks->pop(1);
            }
        }
    }
}
