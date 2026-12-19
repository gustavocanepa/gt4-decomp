/* Validates a typed message and sends it to the peer named by the 64-bit id: type below 6, sub
 * below 0x100, a payload of 1..0x1FE bytes (0x1F when longer) and a non-null data pointer, else
 * 0x17; an id the library reports as null is rejected with 0x17 too. The packet carries the
 * payload followed by the 2-byte {type, sub} header and goes out through the sender's send
 * slot with the configured port; a send failure returns 0x25, success 0. */
struct Entry { void *ptr; int size; };
struct Packet {
    Entry entries[8]; int size, count;
    void init() { count=0; size=0; }
    void add(void * const p, const int n) {
        if (count < 8) {
            entries[count].ptr=p;
            entries[count].size=n;
            size = size+n;
            count = count+1;
        }
    }
};
typedef unsigned long long U64 __attribute__((aligned(4)));
struct Id { U64 v; };
struct Header { unsigned char type, sub; };
struct Settings { char pad[0x6C]; int port; };
struct Api { char pad[0x48]; int (*send)(int, U64, int, Packet *); };
struct Lib { char pad[0x70]; int (*isNull)(U64); };
extern Settings *D_0064B47C;
extern Api *D_0064B4BC;
extern Lib *D_0064B4B0;
extern int D_0064B4F4;

extern "C" int func_00531F40(int c, Id id, unsigned int type, unsigned int sub, int len, void *data) {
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
    if (D_0064B4B0->isNull(id.v))
        return 0x17;
    packet.init();
    hdr.type = type;
    hdr.sub = sub;
    packet.add(data, len);
    packet.add(&hdr, 2);
    if (D_0064B4BC->send(D_0064B4F4, id.v, D_0064B47C->port, &packet) != 0)
        return 0x25;
    return 0;
}
