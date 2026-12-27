#ifndef GT4_DATAGRAM_SOCKET_H
#define GT4_DATAGRAM_SOCKET_H

#include "list_request.h"
#include "peer_message.h"

/* The two records of the datagram library (D_0064B4BC) and the messages in their queues. All names
 * are inferred. func_00528BA8 allocates a socket and its array of peers and copies the
 * DatagramConfig into it; func_0052AA18 finds a free peer. */

struct Session;                 /* asks for this host's public address; func_0053DFD8 makes it */

typedef struct QueuedMessage {
    unsigned int size;          /* 0: the entry is empty */
    struct QueuedMessage *next;
    unsigned char data[4];      /* `size` bytes */
} QueuedMessage;

/* A ring buffer of messages, set up by func_0052D448. */
typedef struct MessageQueue {
    int word0;
    int position;
    unsigned int size, used;    /* in bytes */
    void *buffer;
    QueuedMessage *head;
} MessageQueue;

/* What arrives: a word with flags and the connection's id (0x3FF), then acknowledgements when
 * 0x4000 is set, then records. */
typedef struct DatagramHeader {
    unsigned short flags;
    unsigned short body[1];
} DatagramHeader;

struct DatagramPeer {
    unsigned int state;         /* 0: free, 13: connected; cases of func_0052A588 */
    int reason;                 /* passed to onEvent */
    PeerAddress address;
    int port;
    MessageQueue sendQueue, receiveQueue;
    TimeStamp received, sent;   /* when the last datagram came and went */
    TimeStamp roundTrip;        /* running while roundTripSequence is not 0 */
    unsigned short roundTripSequence;
    char pad5E[2];
    unsigned int deviation, average;    /* of the round trip, func_0052CEA0 */
    unsigned int retryTime;
    unsigned short word6C;
    unsigned short id;          /* the connection's, low ten bits of a datagram's first word */
    int remoteId;               /* the `id` of the other end's socket */
    unsigned short sendSequence;
    unsigned short unorderedSequence;   /* last one received with 0x2000 */
    unsigned short sequence;            /* last one received with 0x4000 */
    char pad7A[2];
    int unsent;
    int word80;
    int index;                  /* in the socket's array */
    char pad88[4];
    PeerDataCallback onData;
    PeerEventCallback onEvent;
    unsigned short ackCount;
    unsigned short acks[512];
    char pad496[2];
    void *context;
};

struct DatagramSocket {
    NetSocket *socket;
    DatagramPeer *peers;
    struct Session *session;
    MessageQueue received;      /* from addresses without a peer; address and port precede each record */
    MessageQueue broadcast;     /* func_0052B508 sends these to broadcastAddress */
    TimeStamp broadcastSent;
    int broadcastNow;
    unsigned char *sendBuffer;
    DatagramHeader *receiveBuffer;      /* 0x5AA bytes, func_0052CF60 */
    unsigned int peerCount;
    int queueSizes[2];          /* of a peer's sendQueue and receiveQueue */
    unsigned int maxSize;
    unsigned int timeout;
    int word64;
    int id;                     /* random, 1 to 0x3FE */
    unsigned short sequence;
    char pad6E[2];
    int accepted;               /* nonzero: answer a new connection at once */
    int requesting;             /* a DatagramRequest is running */
    PeerAddress broadcastAddress;
    int port;
    void (*onDatagram)(DatagramSocket *socket, PeerAddress from, int port, unsigned char *data, int size,
                       void *context);
    PeerEventCallback onEvent;  /* copied to each new peer, with the next two */
    PeerDataCallback onData;
    void *context;
    void (*requestDone)(DatagramSocket *socket, int failed, PeerAddress address, int port, void *context);
    void *requestContext;
};

/* What func_0052C9B0 returns, in one register: 0, 3 when the queue has no entry, or an error of
 * func_0052D5A8. The type and its constructor are inferred; callers use only the number. */
typedef struct DatagramStatus {
    int code;
#ifdef __cplusplus
    DatagramStatus(int c) : code(c) {}
#endif
} DatagramStatus;

/* The sizes func_00528BA8 allocates. */
typedef char MessageQueueSizeCheck[sizeof(MessageQueue) == 0x18 ? 1 : -1];
typedef char DatagramPeerSizeCheck[sizeof(DatagramPeer) == 0x49C ? 1 : -1];
typedef char DatagramStatusSizeCheck[sizeof(DatagramStatus) == 4 ? 1 : -1];
typedef char DatagramSocketSizeCheck[sizeof(DatagramSocket) == 0x9C ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif

int func_0053A878(void *now);

/* A random number from 1 to limit - 1. */
unsigned int func_00528940(unsigned int limit);
/* Allocates a queue's buffer of `size` bytes, a multiple of 4 above 8. Returns 0, 2 or 100. */
int func_0052D448(MessageQueue *queue, unsigned int size)
#ifdef __cplusplus
    throw()
#endif
    ;
void func_0052D4E0(MessageQueue *queue)
#ifdef __cplusplus
    throw()
#endif
    ;

int func_00528BA8(DatagramSocket **out, DatagramConfig *config);
void func_00528E38(DatagramSocket *socket);
int func_0052CF60(DatagramSocket *socket);
int func_0052D068(DatagramSocket *socket);
int func_0052D158(DatagramConfig *config, DatagramSocket **out);

int func_0052B610(DatagramSocket *socket);
int func_0052B6A0(DatagramSocket *socket, PeerAddress from, int port, unsigned int size);
int func_0052BAD0(DatagramSocket *socket, DatagramPeer *peer, DatagramHeader *message, unsigned char *record);
int func_0052BFC0(DatagramSocket *socket, DatagramPeer **out, DatagramHeader *message, PeerAddress from, int port);
int func_0052C300(DatagramSocket *socket, unsigned char *record, DatagramPeer *peer);
int func_0052C3D8(DatagramPeer *peer);
int func_0052C428(DatagramSocket *socket, DatagramHeader *message, DatagramPeer *peer);
int func_0052C4A8(DatagramPeer *peer, unsigned short *acks, unsigned int size, unsigned short *used);
int func_0052C640(DatagramSocket *socket, unsigned char *record, DatagramPeer *peer);
DatagramStatus func_0052C9B0(DatagramSocket *socket, unsigned char *record, PeerAddress from, int port);
DatagramPeer *func_0052CAE0(DatagramSocket *socket, DatagramHeader *message, PeerAddress from, int port);

#ifdef __cplusplus
}
#endif

#endif
