typedef unsigned char u8; typedef unsigned short u16;
struct Entry { char pad[0x36]; u16 seq[4]; char tail[6]; };
struct Group { Entry **list; Entry *other[3]; int pad; int mode; };
struct Part { void *data; int size; };
struct Packet { Part parts[8]; int total, count; };
struct Obj { char pad[0x84]; Entry *entries; Group *groups; char p2[4]; Entry **scratch; char p3[8]; u16 count; char p4[0x1e]; unsigned int n; };
extern "C" void func_00526040(Obj *, int *, u16 *);
extern "C" u16 func_00525648(int, u16);
extern "C" int func_00538F70(u8 *, u16);
extern "C" int func_00538EC8(u8 *, u8);
extern "C" int func_00527510(Obj *, Entry **, unsigned, u16, Packet *);
inline u16 sentinel() { return 0xfffe; }
extern "C" int func_00525390(Obj *o, u8 group, u8 chan, u16 kind, u8 flags, Packet *packet) {
    u8 h[8];
    u16 index;
    Entry *out[3];
    int unused;
    unsigned n, i;
    /* A variable, not a literal: the store's constant then outranks the slot address in local-alloc. */
    int len = sizeof(h);
    index = sentinel();
    unused = 0;
    if (!o) return 2;
    if (group >= o->n) return 2;
    if (chan >= 4) return 2;
    if (!packet) return 2;
    func_00526040(o, &unused, &index);
    if (index >= o->count) return 0xD4ED;
    if (o->groups) {
        Group *g = o->groups + group;
        func_00538F70(h, func_00525648(0xB, (u16)(packet->total + len)));
        Entry *entries = o->entries; int c2 = chan * 2;
        u16 *seq = (u16 *)(c2 + (index * 0x44 + (int)entries) + 0x36);
        func_00538F70(h + 2, (*seq)++);
        func_00538F70(h + 4, index);
        func_00538EC8(h + 6, group | (chan << 6));
        func_00538EC8(h + 7, ((flags & 0xF) << 4) | (kind & 0xF));
        if (packet->count < 8) {
            packet->parts[packet->count].data = h;
            packet->parts[packet->count].size = len;
            packet->total += len;
            packet->count++;
        }
        if (o->entries + index != g->list[index]) return 0xD4EE;
        if (g->mode == 1) {
            n = 0;
            for (i = 0; i < 3; i++) {
                Entry *e = g->other[i];
                if (e) out[n++] = e;
            }
            func_00527510(o, out, n, kind, packet);
            return 0;
        } else if (g->mode == 0) {
            n = 0;
            i = 0;
            if (o->count) do {
                if (i != index && g->list[i]) o->scratch[n++] = g->list[i];
                i++;
            } while (i < o->count);
            func_00527510(o, o->scratch, n, kind, packet);
        }
    }
    return 0;
}
