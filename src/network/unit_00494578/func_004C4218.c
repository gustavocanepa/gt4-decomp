/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Validates a received block (header magic and id, table kind, length) and registers it in the
 * first free entry of D_006452D4's state: the header's offsets are turned into pointers into the
 * block and the table's record count is set (kind 0) or checked (kind 0xE0000000).
 * word holds the header word being checked (magic, then id). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* Big-endian block header. */
typedef struct WnnBlockHeader WnnBlockHeader;
struct WnnBlockHeader {
    u8 magic[4];
    u8 size[4];
    u8 a[4];
    u8 b[4];
    u8 c[4];
    u8 d[4];
    u8 id[4];
};

/* Received table: this header, then count + 6 words, then count + 6 16-bit values
 * (func_004C16C8 clears both arrays with these lengths). */
typedef struct WnnBlockTable WnnBlockTable;
struct WnnBlockTable {
    u8 kind[4];
    u8 pad4[4];
    u8 info[2];
    u16 count;
    u32 words[6];
};

typedef struct Entry Entry;
struct Entry {
    u8 used;
    u8 *a;
    u8 *b;
    int size;
    short kind;
    u8 *c;
    u8 *d;
    u32 *words;
    u16 *shorts;
    u16 *count;
    u8 *info;
};

typedef struct State State;
struct State {
    Entry entry[4];
    u8 count;
};

typedef struct Root Root;
struct Root {
    char pad[0x24];
    State *s;
};

extern Root *D_006452D4;
void func_004C16C8(State *, int);
void func_004C4B98(unsigned int, WnnBlockTable *);
void func_004C14A0(State *, int, int);

#define GET32(p) ((((p)[0] << 24) & 0xff000000) | (((p)[1] << 16) & 0xff0000) | (((p)[2] << 8) & 0xff00) | ((p)[3] & 0xff))

#define KIND_SHARED 0xE0000000
#define ERR_BAD_BLOCK 0x80004457
#define ERR_NO_ENTRY 0x80004557

int func_004C4218(WnnBlockHeader *h, long code, WnnBlockTable *t, int n)
{
    int i;
    int word, kind;
    u16 records;
    int a, b, size, c, d;
    u32 wordBytes;

    word = GET32(h->magic);
    if (word != 1) return ERR_BAD_BLOCK;
    word = GET32(h->id);
    if (word == 0) return ERR_BAD_BLOCK;
    if (word != (int)code) return ERR_BAD_BLOCK;
    kind = GET32(t->kind);
    if (kind != 0 && kind != (int)KIND_SHARED) return ERR_BAD_BLOCK;
    if (n < 12 || (records = (unsigned int)(n - 12) / 6) < 7) return ERR_BAD_BLOCK;
    records -= 6;
    if (t == 0 || (kind == (int)KIND_SHARED && records != t->count)) return ERR_BAD_BLOCK;
    for (i = 0; i < 1; i++) {
        if (D_006452D4->s->entry[i].a == 0) break;
    }
    if (i == 1) return ERR_NO_ENTRY;
    size = GET32(h->size);
    a = GET32(h->a);
    b = GET32(h->b);
    c = GET32(h->c);
    d = GET32(h->d);
    D_006452D4->s->entry[i].used = 0;
    D_006452D4->s->entry[i].a = (u8 *)h + a;
    D_006452D4->s->entry[i].b = (u8 *)h + b;
    D_006452D4->s->entry[i].size = size;
    D_006452D4->s->entry[i].kind = 4;
    D_006452D4->s->entry[i].c = (u8 *)h + c;
    D_006452D4->s->entry[i].d = (u8 *)h + d;
    D_006452D4->s->entry[i].info = t->info;
    D_006452D4->s->entry[i].words = t->words;
    D_006452D4->s->entry[i].count = &t->count;
    if (kind == 0) *D_006452D4->s->entry[i].count = records;
    wordBytes = (*D_006452D4->s->entry[i].count + 6) * sizeof(u32);
    D_006452D4->s->entry[i].shorts = (u16 *)((u8 *)t->words + wordBytes);
    if (kind == 0) {
        func_004C16C8(D_006452D4->s, i);
        func_004C4B98(KIND_SHARED, t);
    } else {
        func_004C14A0(D_006452D4->s, i, 1);
    }
    D_006452D4->s->count++;
    return i;
}
