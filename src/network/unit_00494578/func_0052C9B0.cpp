#include "datagram_socket.h"

extern "C" QueuedMessage *func_0052DD98(MessageQueue *);
extern "C" int func_0052D5A8(MessageQueue *, QueuedMessage *, MessageBuffers *);

union Word {
    unsigned char b[2];
    unsigned short h;
};

/* A record's first two bytes as func_0052C640 reads them: 11 length bits and 5 type bits. */
struct RecordHeader {
    Word length, type;
    unsigned short size;        /* of the header itself */
};

/* Precedes each record in the socket's own queue. */
struct RecordSender {
    PeerAddress address;
    int port;
};

/* Queues a record that came from an address without a peer, preceded by that address and port.
 * Returns 3 when the queue has no entry, otherwise the result of func_0052D5A8 (0: queued). */
extern "C" DatagramStatus func_0052C9B0(DatagramSocket *socket, unsigned char *record, PeerAddress from, int port) {
    RecordSender sender;
    MessageBuffers message;
    RecordHeader header;

    sender.address = from;
    sender.port = port;
    header.type.b[0] = record[0];
    header.type.b[1] = record[1];
    header.length.b[0] = record[0];
    header.length.b[1] = record[1];
    header.length.h &= 0x7FF;
    header.type.h &= 0xF800;
    if (header.type.h & 0x6000) header.size = 4;
    else header.size = 2;
    message.init();
    message.add(record, header.size + header.length.h);
    message.add(&sender, sizeof(sender));
    QueuedMessage *last = func_0052DD98(&socket->received);
    if (!last) return 3;
    return func_0052D5A8(&socket->received, last, &message);
}
