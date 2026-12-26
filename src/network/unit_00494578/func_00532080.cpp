#include "peer_message.h"

/* Validates a typed message and sends it, payload plus a 2-byte {type, sub} header, either to the
 * default peer (id 0xFFFF, at the address that func_00535D78 returns) or to the given id. */
struct Api2 { char pad[0x44]; int (*send)(int, unsigned short, unsigned short, MessageBuffers *); };
struct Obj { char pad[0x104]; unsigned int id; char pad108[0x164 - 0x108]; int handle; };
extern Api2 *D_0064B4B8;
extern "C" int func_00536590(int, unsigned short *);
extern "C" PeerAddress func_00535D78(Obj *);

extern "C" int func_00532080(signed char c, Obj *obj, unsigned int id, unsigned int type, unsigned int sub,
                             int len, void *data) {
    MessageBuffers packet;
    MessageTrailer hdr;
    unsigned short x = 0;
    int r;
    if (type >= 6)
        return 0x17;
    if (sub >= 0x100)
        return 0x17;
    if (len <= 0)
        return 0x17;
    if (len >= 0x1FF)
        return 0x1F;
    if (data == 0)
        return 0x17;
    r = func_00536590(c, &x);
    if (r != 0)
        return r;
    packet.init();
    hdr.type = type;
    hdr.subtype = sub;
    packet.add(data, len);
    packet.add(&hdr, 2);
    if (id == 0xFFFF) {
        if (D_0064B4BC->send(D_0064B4F4, func_00535D78(obj).value, (unsigned short)D_0064B47C->messagePort, &packet) != 0)
            return 0x25;
    } else if (id != obj->id) {
        if (D_0064B4B8->send(obj->handle, id, x, &packet) != 0)
            return 0x25;
    }
    return r;
}
