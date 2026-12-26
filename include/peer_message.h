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

/* Address library, D_0064B4B0. func_005209E8 fills the table, so each slot's
 * arguments are those of the function it stores there. */
typedef struct PeerAddressOps {
    char pad0[0x40];
    int (*queryFirst)(PeerAddress *out);  /* func_00523130: the word at D_0064B448 */
    int (*querySecond)(PeerAddress *out); /* func_00523160: the word at D_0064B44C */
    char pad48[0x64 - 0x48];
    int (*finish)(void);
    char pad68[0x6C - 0x68];
    void (*clear)(PeerAddress *out);
    int (*isNull)(PeerAddressBits address);
    int (*isSame)(PeerAddressBits a, PeerAddressBits b);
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
struct DatagramConfig;
struct DatagramRequest;
typedef struct DatagramOps {
    char pad0[0x20];
    int (*request)(DatagramSocket *socket, struct DatagramRequest *request);
    char pad24[0x48 - 0x24];
    int (*send)(DatagramSocket *socket, PeerAddressBits to, int port, MessageBuffers *message);
    char pad4C[0x60 - 0x4C];
    int (*service)(DatagramSocket *socket);          /* func_0052A3F8 */
    int (*serviceAndNotify)(DatagramSocket *socket); /* func_0052A588 */
    int (*open)(struct DatagramConfig *config, DatagramSocket **out);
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
    char pad5C[4];
    PeerAddress address60;
    int port68;
    int messagePort;
    int word70;
} NetworkSettings;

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

static __inline__ int isNullPeerAddress(const PeerAddress *address)
{
    return D_0064B4B0->isNull(address->value);
}

static __inline__ int isSamePeerAddress(const PeerAddress *a, const PeerAddress *b)
{
    return D_0064B4B0->isSame(a->value, b->value);
}

#ifdef __cplusplus
}
#endif

#endif
