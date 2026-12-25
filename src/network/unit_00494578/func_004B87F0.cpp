/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Joins the text of the active group's type-6 entries, at most limit of them, in a temporary
 * zero-terminated 16-bit string and converts it into the group's output buffer, which is returned
 * through out. When fill is not zero, every character of the output is replaced by it.
 */
struct Ent { signed char type; char pad1[3]; short start; short end; };
struct Group {
    int x; char pad4[4]; unsigned short *src; char *out;
    char pad10[0x214 - 0x10]; volatile int count; Ent ents[64]; char pad418[4];
};
struct S { char pad0[4]; int n; char pad8[0x18]; Group groups[2]; int active; int cursor; };
extern "C" char *func_004B9820(char *, const unsigned short *);
extern "C" void *memcpy(void *, const void *, unsigned int);

extern "C" void func_004B87F0(S *s, char **out, int limit, unsigned char fill) {
    int pos = 0, done = 0, i = 0;
    Group *g = &s->groups[s->active];
    unsigned short *buf = new unsigned short[s->n];
    while (i < g->count) {
        Ent &e = g->ents[i++];
        if (e.type == 6) {
            done++;
            memcpy(buf + pos, g->src + e.start, (e.end - e.start) * 2);
            buf[pos + (e.end - e.start)] = 0;
            pos += e.end - e.start;
            if (done >= limit)
                break;
        }
    }
    func_004B9820(g->out, buf);
    *out = g->out;
    if (fill != 0) {
        for (int k = 0; ((unsigned char *)*out)[k] != 0; k++) {
            (*out)[k] = fill;
        }
    }
    delete buf;
}
