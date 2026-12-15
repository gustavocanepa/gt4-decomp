/* Validates a typed message and sends it to the given peer Id: payload plus a 2-byte {type, sub}
 * header; a null peer Id (id API slot 0x70) is rejected. C sibling of func_00532080. */
typedef struct Entry { void *ptr; int size; } Entry;
typedef struct Packet { Entry entries[8]; int size, count; } Packet;
typedef struct Id { unsigned int lo, hi; } Id;
typedef struct Header { unsigned char type, sub; } Header;
typedef struct Settings { char pad[0x6C]; int port; } Settings;
typedef struct Api { char pad[0x48]; int (*send)(int, Id, int, Packet *); } Api;
typedef struct IdApi { char pad[0x70]; int (*isNull)(Id); } IdApi;
extern Settings *D_0064B47C;
extern IdApi *D_0064B4B0;
extern Api *D_0064B4BC;
extern int D_0064B4F4;

static inline void packet_add(Packet *pk, void *p, int n) {
    if (pk->count < 8) {
        pk->entries[pk->count].ptr = p;
        pk->entries[pk->count].size = n;
        pk->count++;
        pk->size += n;
    }
}
int func_00531F40(int c, Id id, unsigned int type, unsigned int sub, int len, void *data) {
    Header hdr;
    Packet packet;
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
    if (D_0064B4B0->isNull(id))
        return 0x17;
    packet.count = 0;
    packet.size = 0;
    hdr.type = type;
    hdr.sub = sub;
    packet_add(&packet, data, len);
    if (packet.count < 8) {
        packet.entries[packet.count].ptr = &hdr;
        packet.entries[packet.count].size = 2;
        packet.size += 2;
        packet.count++;
    }
    if (D_0064B4BC->send(D_0064B4F4, id, D_0064B47C->port, &packet) != 0)
        return 0x25;
    return 0;
}
