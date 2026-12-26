/* Individual instruction match (267/267), but not part of the build.
 * The return contract of func_0052C9B0 on the successful queue path is unresolved
 * in the existing C++ source; this caller relies on that return value.
 * Therefore keep this candidate outside src and the progress count. */
#include "datagram_socket.h"
extern int func_0052C9B0(DatagramSocket *, unsigned char *, PeerAddress, int);

/* Session-key library, D_0064B710; func_005426D8 fills the table. */
struct Hooks {
    char pad0[0x40];
    int (*verify)(int which, int peer, unsigned int checksum, void *data, unsigned int size); /* func_00544228 */
};
extern struct Hooks *D_0064B710;

/* A record header, read as func_0052AF10 reads it: 5 type bits, 11 length bits. */
#define GET_KIND(p, k) { ((unsigned char *)(k))[0] = (p)[0]; ((unsigned char *)(k))[1] = (p)[1]; *(k) &= 0xF800; }
#define GET_LEN(p, l) { ((unsigned char *)(l))[0] = (p)[0]; ((unsigned char *)(l))[1] = (p)[1]; *(l) &= 0x7FF; }
#define GET_SIZE(k, s) { if ((k) & 0x6000) *(s) = 4; else *(s) = 2; }

/* Handles one datagram received for a connection (names are inferred).
   The buffer starts with a flags/id word, then optional acknowledgements (0x4000), then records.
   Each record has a 2-byte header (5 type bits, 11 length bits), 2 more header bytes when the type
   has a bit of 0x6000, the body, and a 4-byte checksum when the type has 0x8000.
   `from`, `port` and `size` are the sender's address and port and the datagram's size.
   A datagram for an unknown peer may open one (0x800) or is answered directly (id 0x1C3). For a known or
   new peer, every record is checked and passed to the handshake or data handler.
   Returns 0, 2 for a refused sender, 0xD2F5 for a malformed datagram, or a handler's error. */
int func_0052B6A0(DatagramSocket *socket, PeerAddress from, int port, unsigned int size)
{
    unsigned short ackSize;
    unsigned short length;
    unsigned short type;
    unsigned short bodyType;
    unsigned short bodyOffset;
    unsigned short sizeType;
    unsigned short headerSize;
    /* The original stores this zero; every path overwrites it before reading. */
    DatagramPeer *peer = 0;
    int checksum;
    int handshake = 0;
    int status = 0;
    int more = 0;
    DatagramHeader *msg;
    unsigned int pos;
    unsigned char *record;
    unsigned char *body;
    unsigned char *data;
    int hasChecksum;
    int r;

    if (isNullPeerAddress(&from)) return 2;
    if (!port) return 2;
    msg = socket->receiveBuffer;
    pos = 2;
    peer = func_0052CAE0(socket, msg, from, port);
    if (peer) {
        func_0053A878(&peer->received);
        if (msg->flags & 0x4000) {
            ackSize = 0;
            r = func_0052C4A8(peer, msg->body, size - 2, &ackSize);
            if (r) return r;
            pos = ackSize + 2;
        }
    }
    if (size == pos) return 0;
    if (size - pos < 2) return 0xD2F5;
    record = (unsigned char *)msg + pos;
    GET_LEN(record, &length);
    if (peer) {
        if (msg->flags & 0x1000) {
            r = func_0052C3D8(peer);
            if (r) return r;
        }
        if (msg->flags & 0x2000) {
            r = func_0052C300(socket, record, peer);
            if (r) return r;
        }
    }
    if (msg->flags & 0x8000) {
        if (peer == 0) {
            if (msg->flags & 0x800) {
                r = func_0052BFC0(socket, &peer, msg, from, port);
                if (r) return r;
                if (peer) {
                    more = 1;
                    handshake = 1;
                }
            } else if ((msg->flags & 0x3FF) == 0x1C3) {
                r = func_0052C9B0(socket, record, from, port);
                if (r) return r;
            }
        } else {
            GET_KIND(record, &type);
            if (msg->flags & 0x800) {
                more = 1;
                handshake = 1;
            } else if (length == 0) {
                r = func_0052C428(socket, msg, peer);
                if (r) return r;
            } else {
                more = 1;
            }
        }
    }
    if (!more) return 0;
    while (status == 0 && pos < size) {
        record = (unsigned char *)msg + pos;
        GET_KIND(record, &bodyType);
        GET_SIZE(bodyType, &bodyOffset);
        data = body = record + bodyOffset;
        GET_LEN(record, &length);
        GET_KIND(record, &type);
        GET_KIND(record, &sizeType);
        GET_SIZE(sizeType, &headerSize);
        pos += headerSize + length;
        if (type & 0x8000) {
            pos += 4;
            __builtin_memcpy(&checksum, body + length, 4);
            hasChecksum = 1;
        } else {
            checksum = 0;
            hasChecksum = 0;
        }
        if (size < pos) {
            status = 0xD2F5;
            break;
        }
        if (hasChecksum) {
            if (handshake) {
                data = body + 0xC;
                length -= 0xC;
            }
            if (D_0064B710->verify(-1, peer->index, checksum, data, length)) {
                status = 0xD2F5;
                break;
            }
        }
        if (handshake == 0) {
            status = func_0052C640(socket, record, peer);
        } else {
            status = func_0052BAD0(socket, peer, msg, record);
        }
    }
    return status;
}
