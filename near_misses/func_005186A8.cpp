/* compiler: ee-gcc2.96-nsa-g */
/* NOT MATCHING: 9 of 186 instructions differ (reported by contributor). Not part of the build. */
/* Sends queued data for every record in the local player's range. For each active record it asks
   func_00538530 how many bytes are waiting, clamps that to the record's chunk size and to 0xFF,
   and, if the record's byte rate allows it for the time since the last send, builds the packet
   with func_00518418 and sends it with func_00532588 (message 0xE). After a successful send it
   stamps the time, consumes the bytes and refills the record's buffer. A record with nothing
   waiting and its z4 flag set is closed and announced with func_00518540. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct G { char pad[0x104]; u32 id; };
struct Range { char pad[0x10]; u32 base; u32 count; };
struct T { char pad[0xa5f8]; int flags[256]; };
struct Clock {
    char pad[0x5C];
    int now;
};
struct Sub { char b[8]; };
struct Rec {
    u8 state, z1, z2, type, z4, z5;
    char pad6[2];
    u32 owner;
    char padC[4];
    char *start, *end, *limit;
    char pad1C[4];
    int rate;
    char pad24[2];
    u16 chunk;
    int stamp;
    Sub sub;
    u32 size;
    char pad38[4];
    char *source;
};
extern G *D_00854150;
extern T *D_0064B4B4;
extern Clock *D_0064B47C;
extern char D_00853E38[];
extern "C" Range *func_0051B8A8(G *, u32);
extern "C" int func_00515F98(u32 *, G *);
extern "C" Rec *func_00515EE8(int);
extern "C" int func_00538530(Sub *, u32 *);
extern "C" int func_00518418(char *, int, int);
extern "C" int func_00532588(G *, u32, int, int, char *);
extern "C" int func_005380D8(Sub *, u32);
extern "C" int func_00538418(Sub *, int);
extern "C" void *func_005A4724(void *, const void *, u32);
extern "C" void func_00531738(char **);
extern "C" void func_00538068(Sub *);
extern "C" void func_00518540(u32, u32);

extern "C" void func_005186A8(void) {
    u32 id = 0x100;
    u32 n;
    u32 i;
    Range *range;
    G *g = D_00854150;
    if (g == 0) return;
    range = func_0051B8A8(g, g->id);
    if (range == 0) return;
    if (range->base >= 0x200) return;
    if (func_00515F98(&id, g) != 0) return;
    if (id >= 0x40) return;
    for (i = 0; i < range->count; i++) {
        u32 index = i + range->base;
        Rec *rec = func_00515EE8(index);
        if (rec == 0) continue;
        if (rec->state != 2) continue;
        u32 owner = rec->owner;
        if (D_0064B4B4->flags[rec->type] && g->id != id) {
            if (rec->z5) owner = id;
        }
        if (&rec->sub == 0) continue;
        Sub *sub = &rec->sub;
        n = 0;
        if (func_00538530(sub, &n) != 0) continue;
        if (n != 0) {
            u32 chunk = rec->chunk;
            int elapsed = D_0064B47C->now - rec->stamp;
            if (chunk >= n) chunk = n;
            u32 length = 0xFF;
            if (chunk < 0x100) length = chunk;
            n = length;
            /* Bytes about to be sent: the payload for the rate check, then the whole packet. */
            u32 size = n;
            if (size * 1000 < rec->rate * elapsed * 1.02) {
                size = func_00518418(D_00853E38, index, size);
                if (func_00532588(g, owner, 0xE, size, D_00853E38) == 0) {
                    rec->stamp = D_0064B47C->now;
                    func_005380D8(sub, n);
                    func_00538418(sub, 1);
                    func_005A4724(rec->start, rec->source, rec->size);
                }
            }
        } else if (rec->z4 != 0) {
            func_00531738(&rec->start);
            func_00538068(sub);
            rec->start = 0;
            rec->state = 1;
            func_00518540(owner, index);
        }
    }
}

