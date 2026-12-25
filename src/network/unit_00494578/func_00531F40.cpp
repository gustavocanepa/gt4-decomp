/* Sends a typed message to the peer with the given id: the payload followed by a 2-byte {type, sub}
 * header, on the configured port. Returns 0x17 when type is 6 or more, sub is 0x100 or more, the
 * payload is empty or missing, or the id is null; 0x1F when the payload is longer than 0x1FE bytes;
 * 0x25 when the send fails; 0 on success. The first argument is not used. */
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
typedef unsigned long long Key8 __attribute__((aligned(4)));
struct Id { Key8 value; };
struct Header { unsigned char type, sub; };
struct Settings { char pad[0x6C]; int port; };
struct Api { char pad[0x48]; int (*send)(void *, Key8, int, Packet *); };
struct Lib { char pad[0x70]; int (*isNull)(Key8); };
extern Settings *D_0064B47C;
extern Api *D_0064B4BC;
extern Lib *D_0064B4B0;
extern void *D_0064B4F4;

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
    if (D_0064B4B0->isNull(id.value))
        return 0x17;
    packet.init();
    hdr.type = type;
    hdr.sub = sub;
    packet.add(data, len);
    packet.add(&hdr, 2);
    if (D_0064B4BC->send(D_0064B4F4, id.value, D_0064B47C->port, &packet) != 0)
        return 0x25;
    return 0;
}
