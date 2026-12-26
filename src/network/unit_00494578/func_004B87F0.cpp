/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Joins the text of the active group's type-6 entries, at most limit of them, in a temporary
 * zero-terminated 16-bit string and converts it into the group's output buffer, which is returned
 * through out. When fill is not zero, every character of the output is replaced by it.
 */
struct TextEditorEntry { signed char type; char pad1[3]; short start; short end; };
struct TextEditorGroup {
    int x; char pad4[4]; unsigned short *src; char *out;
    char pad10[0x214 - 0x10]; volatile int count; /* Existing retail-match qualifier; concurrency is not established. */ TextEditorEntry ents[64]; char pad418[4];
};
struct TextEditor { char pad0[4]; int n; char pad8[0x18]; TextEditorGroup groups[2]; int active; int cursor; int busy; };
extern "C" char *func_004B9820(char *, const unsigned short *);
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void *func_005C15B0(int);
extern "C" void func_005C1628(void *) throw();

extern "C" void func_004B87F0(TextEditor *s, char **out, int limit, unsigned char fill) {
    int pos = 0, done = 0, i = 0;
    TextEditorGroup *g = &s->groups[s->active];
    /* Same explicit legacy allocation/release pair as 004B6880, 004B8198 and 004B8550. */
    unsigned short *buf = (unsigned short *)func_005C15B0(s->n * 2);
    while (i < g->count) {
        TextEditorEntry &e = g->ents[i++];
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
    func_005C1628(buf);
}
