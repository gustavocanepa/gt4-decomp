/* Dispatch a datagram from 0052B610. The caller owns the receive buffer and
 * guarantees the two-byte packet header. Connection pointers refer to slots
 * managed by the transport. Layouts and callback names are provisional. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

enum { BAD_PACKET = 0xD2F5, REQUEST_PREFIX = 12 };

struct Address { u32 lo, hi; };
struct Connection { char pad0[0x44]; char receiveTimer[8]; char pad4C[0x38]; int peerId; };
struct Packet { u16 flags; u8 body[0x5AA - 2]; };
struct Transport { char pad0[0x4C]; struct Packet *packet; };
struct NetworkOps { char pad0[0x70]; int (*rejectAddress)(struct Address); };
struct PacketHooks { char pad0[0x40]; int (*checkTrailer)(int, int, int, u8 *, u16); };
extern struct NetworkOps *D_0064B4B0;
extern struct PacketHooks *D_0064B710;
extern struct Connection *func_0052CAE0(struct Transport *, struct Packet *, struct Address, int);
extern int func_0053A878(void *);
extern int func_0052C4A8(struct Connection *, u8 *, u32, u16 *);
extern int func_0052C3D8(struct Connection *);
extern int func_0052C300(struct Transport *, u8 *, struct Connection *);
extern int func_0052BFC0(struct Transport *, struct Connection **, struct Packet *, struct Address, int);
extern int func_0052C9B0(struct Transport *, u8 *, struct Address, int);
extern int func_0052C428(struct Transport *, struct Packet *, struct Connection *);
extern int func_0052C640(struct Transport *, u8 *, struct Connection *);
extern int func_0052BAD0(struct Transport *, struct Connection *, struct Packet *, u8 *);

/* Records can start at odd offsets. Copy the little-endian bytes before
 * selecting the low 11 bits (length) or high five bits (flags). */
#define READ_FIELD(src, mask, field) ( \
    ((u8 *)&(field))[0] = (src)[0], \
    ((u8 *)&(field))[1] = (src)[1], \
    (field) &= (mask))

static inline void headerSize(const u16 *flags, u16 *size)
{
    if (*flags & 0x6000) *size = 4;
    else *size = 2;
}

int func_0052B6A0(struct Transport *transport, struct Address addr, int port, u32 received)
{
    u16 ackBytes;
    u16 payloadLength;
    u16 recordFlags;
    u16 bodyFlags;
    u16 bodyOffset;
    u16 advanceFlags;
    u16 headerBytes;
    struct Connection *slot;
    int trailer;
    int isRequest;
    int status = 0;
    int processRecords = 0;
    struct Packet *packet;
    u32 pos;
    u8 *record;
    u8 *first;
    u8 *body;
    u8 *checkedData;
    int hasTrailer;
    int result;

    slot = 0;
    isRequest = 0;
    if (D_0064B4B0->rejectAddress(addr)) return 2;
    if (!port) return 2;
    packet = transport->packet;
    pos = 2;
    slot = func_0052CAE0(transport, packet, addr, port);
    if (slot) {
        func_0053A878(slot->receiveTimer);
        if (packet->flags & 0x4000) {
            ackBytes = 0;
            result = func_0052C4A8(slot, packet->body, received - 2, &ackBytes);
            if (result) return result;
            pos = ackBytes + 2;
        }
    }

    if (received == pos) return 0;
    if (received - pos < 2) return BAD_PACKET;
    first = (u8 *)packet + pos;
    READ_FIELD(first, 0x7FF, payloadLength);
    if (slot) {
        if (packet->flags & 0x1000) {
            result = func_0052C3D8(slot);
            if (result) return result;
        }
        if (packet->flags & 0x2000) {
            result = func_0052C300(transport, first, slot);
            if (result) return result;
        }
    }

    if (packet->flags & 0x8000) {
        if (slot == 0) {
            if (packet->flags & 0x800) {
                result = func_0052BFC0(transport, &slot, packet, addr, port);
                if (result) return result;
                if (slot) {
                    processRecords = 1;
                    isRequest = 1;
                }
            } else if ((packet->flags & 0x3FF) == 0x1C3) {
                result = func_0052C9B0(transport, first, addr, port);
                if (result) return result;
            }
        } else {
            /* The original decodes both fields even though only the length
             * affects the empty-record check below. */
            READ_FIELD(first, 0xF800, recordFlags);
            if (packet->flags & 0x800) {
                processRecords = 1;
                isRequest = 1;
            } else if (payloadLength == 0) {
                result = func_0052C428(transport, packet, slot);
                if (result) return result;
            } else {
                processRecords = 1;
            }
        }
    }

    if (!processRecords) return 0;
    while (pos < received) {
        record = (u8 *)packet + pos;
        /* Locating the body and advancing to the next record each decode
         * the variable-width header independently. */
        READ_FIELD(record, 0xF800, bodyFlags);
        headerSize(&bodyFlags, &bodyOffset);
        checkedData = body = record + bodyOffset;
        READ_FIELD(record, 0x7FF, payloadLength);
        READ_FIELD(record, 0xF800, recordFlags);
        READ_FIELD(record, 0xF800, advanceFlags);
        headerSize(&advanceFlags, &headerBytes);
        pos += headerBytes + payloadLength;

        /* Preserve the original order. It reads the optional trailer before
         * checking the cumulative length against the received byte count. */
        if (recordFlags & 0x8000) {
            pos += 4;
            __builtin_memcpy(&trailer, body + payloadLength, 4);
            hasTrailer = 1;
        } else {
            trailer = 0;
            hasTrailer = 0;
        }
        if (received < pos) {
            status = BAD_PACKET;
            break;
        }
        if (hasTrailer) {
            /* The hook excludes the request prefix. The original assumes
             * it is present and subtracts in the 16-bit length field. */
            if (isRequest) {
                checkedData = body + REQUEST_PREFIX;
                payloadLength -= REQUEST_PREFIX;
            }
            status = BAD_PACKET;
            if (D_0064B710->checkTrailer(-1, slot->peerId, trailer, checkedData, payloadLength)) break;
        }

        if (!isRequest)
            status = func_0052C640(transport, record, slot);
        else
            status = func_0052BAD0(transport, slot, packet, record);
        if (status) goto done;
    }
done:
    return status;
}
