/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Returns the next entry of the active group's list after the stored cursor (skipping type-1
   entries when the group's mode is 2): copies its UTF-16 text span into a fresh buffer, converts
   it into the group's output string, stores that pointer in *out and returns the entry type;
   0 when the list is exhausted. The cursor is read and advanced in memory (s->cursor), which is
   what keeps the entry address recomputed from the index each pass. */
struct Ent { signed char type; char pad1[3]; short start; short end; };
struct Group {
    int x; char pad4[4]; unsigned short *src; char *out;
    char pad10[0x214 - 0x10]; int count; Ent ents[1];
};
struct S { char pad0[0x858]; int active; int cursor; };
extern "C" char *func_004B9820(char *, const unsigned short *);
extern "C" void *func_005A4724(void *, const void *, unsigned);
extern "C" unsigned short *func_005C15B0(int);
extern "C" void func_005C1628(void *) throw();

extern "C" int func_004B86B8(S *s, char **out)
{
    Group *g = (Group *)((char *)s + s->active * 0x41C + 0x20);
    while (s->cursor < g->count) {
        Ent &e = g->ents[s->cursor];
        s->cursor++;
        if (g->x == 2 && e.type == 1)
            continue;
        unsigned short *buf = func_005C15B0((e.end - e.start + 1) << 1);
        func_005A4724(buf, (void *)(e.start * 2 + (int)g->src), (e.end - e.start) * 2);
        buf[e.end - e.start] = 0;
        func_004B9820(g->out, buf);
        *out = g->out;
        func_005C1628(buf);
        return e.type;
    }
    return 0;
}
