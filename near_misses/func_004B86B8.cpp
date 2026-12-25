/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Research only: 77/77 retail instructions match, but not admitted to src.
 * The actual allocation and release calls are retained explicitly, as in
 * 004B6880, 004B8198 and 004B8550; no new[]/scalar-delete expression.
 * The count is non-volatile here, whereas 004B87F0's existing matched source
 * uses volatile. The original reloads count when skipping an entry; that alone
 * does not establish sharing or volatility. The two declarations still need a
 * coherent source-level explanation, plus the actual char** caller contract.
 * A natural consistent qualifier or evidence of real asynchronous use is
 * needed before this is included. This draft is not counted as progress. */
/*
 * Fetches the next entry of the active group and moves the cursor past it. Entries are scanned from
 * the cursor up to the group's count; type-1 entries are skipped when the group's mode is 2. The
 * entry's [start, end) range of the group's 16-bit text is copied to a temporary zero-terminated
 * string and converted into the group's output buffer, which is returned through out. Returns the
 * entry's type, or 0 when no entry is left.
 */
struct TextEditorEntry { signed char type; char pad1[3]; short start; short end; };
struct TextEditorGroup {
    int x; char pad4[4]; unsigned short *src; char *out;
    char pad10[0x214 - 0x10]; int count; TextEditorEntry ents[64]; char pad418[4];
};
struct TextEditor { char pad0[4]; int n; char pad8[0x18]; TextEditorGroup groups[2]; int active; int cursor; int busy; };
extern "C" char *func_004B9820(char *, const unsigned short *);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void *func_005C15B0(int);
extern "C" void func_005C1628(void *) throw();

extern "C" int func_004B86B8(TextEditor *s, char **out) {
    TextEditorGroup *g = &s->groups[s->active];
    while (s->cursor < g->count) {
        TextEditorEntry *e = &g->ents[s->cursor];
        s->cursor++;
        if (g->x == 2 && e->type == 1)
            continue;
        int size = e->end - e->start + 1;
        unsigned short *buf = (unsigned short *)func_005C15B0(size * 2);
        memcpy(buf, g->src + e->start, (e->end - e->start) * 2);
        buf[e->end - e->start] = 0;
        func_004B9820(g->out, buf);
        *out = g->out;
        func_005C1628(buf);
        return e->type;
    }
    return 0;
}
