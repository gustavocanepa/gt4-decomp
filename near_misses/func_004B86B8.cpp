/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 22 of 77 instructions differ (local isolated test). Not part of the build.
 * Natural pointer arithmetic and caller char** validated; the sibling's 64-entry, two-group
 * bounds correction still differs by 2/101 instructions, so the related changes are not integrated. */
/* Returns the next selectable entry of the active group of s and advances the cursor.
   The group is s + active * 0x41C + 0x20; entries are scanned from s->cursor while it is below
   the group's count, moving the cursor past each one. When the group's mode is 2, type-1 entries
   are skipped. For the first entry taken, its substring [start, end) of the group's u16 text is
   copied into a temporary zero-terminated buffer, converted into the group's output buffer by
   func_004B9820, *out is set to that output buffer, the temporary is freed and the entry's type
   is returned. Returns 0 when no entry is left. Same Group/Ent layout as func_004B87F0. */
struct Ent { signed char type; char pad1[3]; short start; short end; };
struct Group {
    int x; char pad4[4]; unsigned short *src; char *out;
    char pad10[0x214 - 0x10]; int count; Ent ents[64]; char pad418[4];
};
struct S { char pad0[4]; int n; char pad8[0x18]; Group groups[2]; int active; int cursor; };
extern "C" char *func_004B9820(char *, const unsigned short *);
extern "C" void *func_005A4724(void *, const void *, unsigned);
extern "C" unsigned short *func_005C15B0(int);
extern "C" void func_005C1628(void *) throw();
extern "C" int func_004B86B8(void *obj, char **out) {
    S *s = (S *)obj;
    Group *g = &s->groups[s->active];
    while (s->cursor < g->count) {
        Ent *e = &g->ents[s->cursor];
        s->cursor++;
        if (g->x == 2 && e->type == 1) continue;
        int len = e->end - e->start;
        unsigned short *buf = func_005C15B0((len + 1) << 1);
        func_005A4724(buf, g->src + e->start, (e->end - e->start) * 2);
        buf[e->end - e->start] = 0;
        func_004B9820(g->out, buf);
        *out = g->out;
        func_005C1628(buf);
        return e->type;
    }
    return 0;
}
