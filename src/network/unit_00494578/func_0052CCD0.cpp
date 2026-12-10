typedef unsigned char u8;
typedef unsigned short u16;

union PacketHeader {
    u8 bytes[2];
    u16 flags;
};

// Provisional layouts recovered from the callers and queue traversal.
struct QueuedPacket {
    int occupied;
    QueuedPacket *next;
    u8 packet[4];
};
struct Connection {
    int state;
    // Opaque transport state, unused here: endpoint address at 0x08,
    // endpoint selector at 0x10, send/receive queues at 0x14/0x2c,
    // timers at 0x44/0x4c/0x54, and outgoing sequence at 0x74.
    // These offsets are relative to Connection; the full layout is provisional.
    char transportState[0x76 - 4];
    u16 remoteSequence;
    u16 expectedSequence;
};

extern "C" u16 func_00528770(const u8 *) throw();
extern "C" QueuedPacket *func_0052DD60(void *);

// Classify an incoming packet before dispatch or receive-queue insertion.
// Packet storage is borrowed. A nonzero discard output suppresses insertion;
// callers may still send a response for a discarded sequence-bearing packet.
extern "C" int func_0052CCD0(Connection *peer, const u8 *packet, int *discard) {
    struct { PacketHeader incoming, queued; } headers;
    *discard = 0;
    if (!peer) return 2;

    // The two headers may originate at unaligned packet addresses.
    headers.incoming.bytes[0] = packet[0];
    headers.incoming.bytes[1] = packet[1];
    int state = peer->state;
    headers.incoming.flags &= 0xF800;
    if (state) {
        if (headers.incoming.flags & 0x4000) {
            u16 sequence = func_00528770(packet);
            // Sequence ordering uses the protocol's 0x7fff window boundary.
            if (peer->expectedSequence >= 0x7FFFU) {
                if (peer->expectedSequence - 0x7FFF < (int)sequence &&
                    peer->expectedSequence >= sequence) {
                    *discard = 1;
                    return 0;
                }
            } else {
                if (peer->expectedSequence >= sequence ||
                    peer->expectedSequence + 0x7FFF < (int)sequence) {
                    *discard = 1;
                    return 0;
                }
            }

            // The receive queue is embedded at connection offset 0x2c.
            QueuedPacket *node = func_0052DD60((char *)peer + 0x2C);
            for (; node; node = node->next) {
                if (node->occupied) {
                    const u8 *queued = node->packet;
                    headers.queued.bytes[0] = queued[0];
                    headers.queued.bytes[1] = queued[1];
                    headers.queued.flags &= 0xF800;
                    if ((headers.incoming.flags & 0x4000) &&
                        (headers.queued.flags & 0x4000) &&
                        sequence == func_00528770(queued)) {
                        *discard = 1;
                        break;
                    }
                }
            }
        } else if (headers.incoming.flags & 0x2000) {
            u16 received = func_00528770(packet);
            if ((short)(peer->remoteSequence - received) >= 0) {
                *discard = 1;
                if (peer->remoteSequence < 0x7FFFU &&
                    (short)func_00528770(packet) < 0) {
                    u16 sequence = func_00528770(packet);
                    *discard = 0;
                    peer->remoteSequence = sequence;
                }
            }
        }
    }
    return 0;
}
