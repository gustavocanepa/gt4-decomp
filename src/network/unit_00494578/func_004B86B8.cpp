/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Fetches the next entry of the active group and moves the cursor past it. Entries are scanned from
 * the cursor up to the group's count; type-1 entries are skipped when the group's mode is 2. The
 * entry's [start, end) range of the group's 16-bit text is copied to a temporary zero-terminated
 * string and converted into the group's output buffer, which is returned through out. Returns the
 * entry's type, or 0 when no entry is left.
 */
struct Ent { signed char type; char pad1[3]; short start; short end; };
struct Group {
    int x; char pad4[4]; unsigned short *src; char *out;
    char pad10[0x214 - 0x10]; int count; Ent ents[64]; char pad418[4];
};
struct S { char pad0[4]; int n; char pad8[0x18]; Group groups[2]; int active; int cursor; };
extern "C" char *func_004B9820(char *, const unsigned short *);
extern "C" void *memcpy(void *, const void *, unsigned int);

extern "C" int func_004B86B8(S *s, char **out) {
    Group *g = &s->groups[s->active];
    while (s->cursor < g->count) {
        Ent *e = &g->ents[s->cursor];
        s->cursor++;
        if (g->x == 2 && e->type == 1)
            continue;
        int size = e->end - e->start + 1;
        unsigned short *buf = new unsigned short[size];
        memcpy(buf, g->src + e->start, (e->end - e->start) * 2);
        buf[e->end - e->start] = 0;
        func_004B9820(g->out, buf);
        *out = g->out;
        delete buf;
        return e->type;
    }
    return 0;
}
