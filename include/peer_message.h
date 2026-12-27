#ifndef GT4_PEER_MESSAGE_H
#define GT4_PEER_MESSAGE_H

/* Types shared by the functions that address a network peer and send it a
 * message. All names are inferred; the original ones are not known.
 *
 * The first word is an IPv4 address: func_005389D8 parses it from dotted text and
 * func_00538A58 writes it back. The null and equality tests (func_005224D0,
 * func_005224E8) look at this word only, and func_0052EA40 and func_0052F688
 * move only its four bytes; the meaning of the second word is not established.
 * Most code moves both words as one 64-bit value and keeps it at 4-byte alignment
 * inside records. */
typedef struct Ipv4Octets {
    char octets[4];
} Ipv4Octets;
typedef unsigned long long PeerAddressBits __attribute__((aligned(4)));
typedef union PeerAddress {
    PeerAddressBits value;
    unsigned int words[2];
    Ipv4Octets ipv4;
} PeerAddress;

/* What open copies into the socket; without one func_00520D58 clears it. */
typedef enum NetSocketType {
    NET_SOCKET_TYPE_0, NET_SOCKET_DATAGRAM, NET_SOCKET_TYPE_2, NET_SOCKET_TYPE_3
} NetSocketType;
typedef struct NetSocketOptions {
    NetSocketType type;         /* the modes of func_00522718, of which only 1 has a known meaning */
    int bufferSize;             /* used by func_00522718 for datagrams */
    int word8;
} NetSocketOptions;

/* A socket of the library below; func_00522098 allocates it, func_00520D88 fills it. */
typedef struct NetSocket {
    int word0;
    int used;
    int handle;
    NetSocketOptions options;
    int port;
    int word1C;                 /* the flag func_00522718 stores through its last argument */
} NetSocket;

/* Socket and address library, D_0064B4B0. func_005209E8 fills the table, so each
 * slot's arguments are those of the function it stores there. */
typedef struct PeerAddressOps {
    char pad0[0x8];
    int (*start)(void);         /* func_00520C48: counted, undone by stop */
    void (*stop)(void);         /* func_00520CB0 */
    char pad10[0x14 - 0x10];
    int (*open)(NetSocket **out, PeerAddressBits address, int port, NetSocketOptions *options); /* func_00520D88 */
    void (*release)(NetSocket *socket); /* func_00520E60 */
    char pad1C[0x20 - 0x1C];
    int (*sendTo)(NetSocket *socket, PeerAddress to, int port, const void *data, int size,
                  int *sent);         /* func_00520F90 */
    char pad24[0x34 - 0x24];
    int (*receiveFrom)(NetSocket *socket, PeerAddress *from, int *port, void *data, int size,
                       unsigned int *received); /* func_00521388 */
    char pad38[0x40 - 0x38];
    int (*queryFirst)(PeerAddress *out);  /* func_00523130: the word at D_0064B448 */
    int (*querySecond)(PeerAddress *out); /* func_00523160: the word at D_0064B44C */
    char pad48[0x5C - 0x48];
    int (*localPort)(NetSocket *socket, int *out); /* func_00521688 */
    char pad60[0x64 - 0x60];
    int (*finish)(void);
    char pad68[0x6C - 0x68];
    void (*clear)(PeerAddress *out);
    int (*isNull)(PeerAddress address);
    int (*isSame)(PeerAddress a, PeerAddress b);
    char pad78[0x80 - 0x78];
    int (*parse)(PeerAddress *out, const char *text);
} PeerAddressOps;

/* Up to eight buffers sent as one message. size is the total in bytes. */
typedef struct MessageBuffer {
    void *data;
    int size;
} MessageBuffer;
typedef struct MessageBuffers {
    MessageBuffer entries[8];
    int size, count;
#ifdef __cplusplus
    void init() { count = 0; size = 0; }
    void add(void *const data, const int length) {
        if (count < 8) {
            entries[count].data = data;
            entries[count].size = length;
            size = size + length;
            count = count + 1;
        }
    }
#endif
} MessageBuffers;

/* Follows the payload that func_00531F40 and func_00532080 send. */
typedef struct MessageTrailer {
    unsigned char type, subtype;
} MessageTrailer;

/* Datagram library, D_0064B4BC; func_00528998 fills the table. Its functions
 * take the socket object as a pointer and test it for null (func_00529E30 for
 * send, func_00529160, func_0052A3F8, func_0052A588). */
typedef struct DatagramSocket DatagramSocket;
/* One remote end of a socket, a 0x49C-byte record of its own. */
typedef struct DatagramPeer DatagramPeer;
/* func_0052A588 calls both: the first when a peer's state changes, the second for each message. */
typedef void (*PeerEventCallback)(DatagramSocket *socket, DatagramPeer *peer, int event, int reason,
                                  void *context);
typedef void (*PeerDataCallback)(DatagramSocket *socket, DatagramPeer *peer, unsigned char *data,
                                 unsigned int size, int word80, void *context);

/* What open copies into the socket. The callbacks receive the socket first. */
typedef struct DatagramConfig {
    int port;
    int peerCount;              /* number of DatagramPeer records */
    int maxSize;                /* of one datagram */
    int queueSizes[2];
    int timeout;
    int word18;                 /* the settings' word70 */
    int broadcast;              /* create the queue that func_0052B508 sends from */
    void *key;
    void (*onDatagram)(DatagramSocket *socket, PeerAddress from, int port, unsigned char *data, int size,
                       void *context);
    PeerEventCallback onEvent;
    PeerDataCallback onData;
    void *context;
} DatagramConfig;

/* A request to another machine; func_0052D0E8 calls done when it ends. */
typedef struct DatagramRequest {
    PeerAddress to;
    int port;
    void (*done)(DatagramSocket *socket, int failed, PeerAddress address, int port, void *context);
    void *context;
} DatagramRequest;

typedef struct DatagramOps {
    char pad0[0x20];
    int (*request)(DatagramSocket *socket, DatagramRequest *request);
    char pad24[0x38 - 0x24];
    void (*closePeer)(DatagramSocket *socket, DatagramPeer *peer); /* func_00529650 */
    char pad3C[0x48 - 0x3C];
    int (*send)(DatagramSocket *socket, PeerAddressBits to, int port, MessageBuffers *message);
    char pad4C[0x60 - 0x4C];
    int (*service)(DatagramSocket *socket);          /* func_0052A3F8 */
    int (*serviceAndNotify)(DatagramSocket *socket); /* func_0052A588 */
    int (*open)(DatagramConfig *config, DatagramSocket **out);
    char pad6C[0x7C - 0x6C];
} DatagramOps;

/* The part of the network settings (D_0064B47C) these functions use. */
typedef struct SettingsBlock {
    int words[19];
} SettingsBlock;
typedef struct NetworkSettings {
    int id;
    SettingsBlock block;
    PeerAddress address50;
    int port58;
    unsigned int time;          /* network time */
    PeerAddress address60;
    int port68;
    int messagePort;
    int word70;
} NetworkSettings;

typedef char PeerAddressSizeCheck[sizeof(PeerAddress) == 8 ? 1 : -1];
typedef char NetSocketOptionsSizeCheck[sizeof(NetSocketOptions) == 0xC ? 1 : -1];
typedef char NetSocketSizeCheck[sizeof(NetSocket) == 0x20 ? 1 : -1];
typedef char PeerAddressOpsSizeCheck[sizeof(PeerAddressOps) == 0x84 ? 1 : -1];
typedef char MessageBuffersSizeCheck[sizeof(MessageBuffers) == 0x48 ? 1 : -1];
typedef char MessageTrailerSizeCheck[sizeof(MessageTrailer) == 2 ? 1 : -1];
typedef char DatagramConfigSizeCheck[sizeof(DatagramConfig) == 0x34 ? 1 : -1];
typedef char DatagramRequestSizeCheck[sizeof(DatagramRequest) == 0x14 ? 1 : -1];
typedef char DatagramOpsSizeCheck[sizeof(DatagramOps) == 0x7C ? 1 : -1];
typedef char NetworkSettingsSizeCheck[sizeof(NetworkSettings) == 0x74 ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif

extern NetworkSettings *D_0064B47C;
extern PeerAddressOps *D_0064B4B0;
extern DatagramOps *D_0064B4BC;
/* Socket the messages go through; func_00532D98 opens it. */
extern DatagramSocket *D_0064B4F4;

int func_00531F40(int unused, PeerAddress to, unsigned int type, unsigned int subtype, int size, void *data);

int func_00531C78(PeerAddress *out);
int func_00530F98(PeerAddress *out);

int func_00520F90(NetSocket *socket, PeerAddress to, int port, const void *data, int size, int *sent)
#ifdef __cplusplus
    throw()
#endif
    ;

static __inline__ int sendToPeerAddressBits(NetSocket *socket, PeerAddressBits to, int port,
                                           const void *data, int size, int *sent)
{
#if defined(__R5900__) && defined(__GNUC__) && __GNUC__ == 2
    return ((int (*)(NetSocket *, PeerAddressBits, int, const void *, int, int *))D_0064B4B0->sendTo)
        (socket, to, port, data, size, sent);
#else
    PeerAddress address;
    address.value = to;
    return D_0064B4B0->sendTo(socket, address, port, data, size, sent);
#endif
}

static __inline__ int sendPeerAddressBits(NetSocket *socket, PeerAddressBits to, int port,
                                          const void *data, int size, int *sent)
{
#if defined(__R5900__) && defined(__GNUC__) && __GNUC__ == 2
    return ((int (*)(NetSocket *, PeerAddressBits, int, const void *, int, int *))func_00520F90)
        (socket, to, port, data, size, sent);
#else
    PeerAddress address;
    address.value = to;
    return func_00520F90(socket, address, port, data, size, sent);
#endif
}


/* The old EE compiler passes both an eight-byte address aggregate and its
 * scalar view in one 64-bit argument register. Its generated aggregate
 * copies differ at these indirect calls. Use the verified EE register
 * representation only on that target; other ABIs call the real aggregate
 * signature (as declared in the table). */
static __inline__ int isNullPeerAddress(const PeerAddress *address)
{
#if defined(__R5900__) && defined(__GNUC__) && __GNUC__ == 2
    return ((int (*)(PeerAddressBits))D_0064B4B0->isNull)(address->value);
#else
    return D_0064B4B0->isNull(*address);
#endif
}

static __inline__ int isSamePeerAddress(const PeerAddress *a, const PeerAddress *b)
{
#if defined(__R5900__) && defined(__GNUC__) && __GNUC__ == 2
    return ((int (*)(PeerAddressBits, PeerAddressBits))D_0064B4B0->isSame)(a->value, b->value);
#else
    return D_0064B4B0->isSame(*a, *b);
#endif
}

#ifdef __cplusplus
}
#endif

#endif
