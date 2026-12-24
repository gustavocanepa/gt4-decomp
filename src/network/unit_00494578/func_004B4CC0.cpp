/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Copies the text of one conversion clause into dst (UTF-16, zero-terminated). The clause's start
   is found by adding up the lengths of the type-2 entries in front of the first entry of type 3, 4
   or 5. Lengths are counted in characters (func_004B4950 computes them), so the skip and the copy
   both step through the text by charSize() code units per character. When the record's length is
   not positive, the whole text fetched by func_004B4CA0 is copied instead. */
typedef unsigned short u16;
struct Entry { signed char type; signed char len; short c; short start; short end; };
struct Block { int state; int kind; char pad[0x20c]; int count; Entry entries[64]; int pending; };
struct Self { char p0[0x18]; u16 *text; char p1c[4]; Block blocks[2]; int current; };

static inline bool isType(Entry *e, int type) { return e->type == type; }

/* Code units taken by the character at s: always one in this build, as in func_004B4950. */
static inline int charSize(const u16 *s) { return 1; }

static inline void copy(const u16 *s, u16 *d) { while ((*d++ = *s++) != 0) ; }
extern "C" void func_004B4CA0(Self *, u16 *, int) throw();

extern "C" void func_004B4CC0(Self *self, Entry *rec, u16 *dst, int size) throw() {
    u16 buf[256];
    Block *b = &self->blocks[1 - self->current];
    int skip = 0;
    for (int i = 0; i < b->count; i++) {
        Entry *e = &b->entries[i];
        if (isType(e, 3) || isType(e, 4) || isType(e, 5)) break;
        if (isType(e, 2)) skip += e->len;
    }
    func_004B4CA0(self, buf, 0x100);
    if (rec->len > 0) {
        int pos = 0;
        for (int i = 0; i < skip; i++) pos += charSize(self->text + pos);
        int out = 0;
        for (int i = 0; i < rec->len; i++) {
            int n = charSize(self->text + pos);
            for (int k = 0; k < n; k++) dst[out + k] = self->text[pos + k];
            out += n;
            pos += n;
        }
        dst[out] = 0;
    } else {
        copy(buf, dst);
    }
}
