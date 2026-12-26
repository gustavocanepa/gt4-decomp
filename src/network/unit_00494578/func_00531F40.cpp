#include "peer_message.h"

/* Sends a typed message to the peer at the given address: the payload followed by a 2-byte
 * {type, subtype} trailer, on the configured port. Returns 0x17 when type is 6 or more, subtype is
 * 0x100 or more, the payload is empty or missing, or the address is null; 0x1F when the payload is
 * longer than 0x1FE bytes; 0x25 when the send fails; 0 on success. The first argument is not
 * used. */
extern "C" int func_00531F40(int, PeerAddress to, unsigned int type, unsigned int subtype, int size, void *data) {
    MessageTrailer trailer;
    MessageBuffers message;
    if (type >= 6)
        return 0x17;
    if (subtype >= 0x100)
        return 0x17;
    if (size <= 0)
        return 0x17;
    if (size >= 0x1FF)
        return 0x1F;
    if (data == 0)
        return 0x17;
    if (isNullPeerAddress(&to))
        return 0x17;
    message.init();
    trailer.type = type;
    trailer.subtype = subtype;
    message.add(data, size);
    message.add(&trailer, 2);
    if (D_0064B4BC->send(D_0064B4F4, to.value, D_0064B47C->messagePort, &message) != 0)
        return 0x25;
    return 0;
}
