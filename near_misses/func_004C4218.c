/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (comma-expression condition built to share the error return; v reused for two unrelated header words). Rewritten naturally it is 216 of 274 instructions off. Not part of the build. */
/* Validates a received block header (length, entry count, kind) and registers it in the first free
 * of the four entries of D_006452D4's state: the five header offsets are read in order (size, a, b,
 * c, d) and turned into pointers into the block. The header checks are one condition that shares
 * the 0x80004457 error return. */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Entry Entry;
struct Entry {
    u8 used;
    u8 *a;
    u8 *b;
    int size;
    short kind;
    u8 *c;
    u8 *d;
    u8 *q0C;
    u8 *data;
    u16 *count;
    u8 *q08;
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
void func_004C4B98(unsigned int, u8 *);
void func_004C14A0(State *, int, int);

#define GET32(p) ((((p)[0] << 24) & 0xff000000) | (((p)[1] << 16) & 0xff0000) | (((p)[2] << 8) & 0xff00) | ((p)[3] & 0xff))

int func_004C4218(u8 *p, long code, u8 *q, int n)
{
    int i;
    int v, k;
    u16 s;
    int a, b, size, c, d;

    v = GET32(p);
    if (v != 1) return 0x80004457;
    v = GET32(p + 0x18);
    if (v == 0) return 0x80004457;
    if (v != (int)code) return 0x80004457;
    k = GET32(q);
    if (k != 0 && k != (int)0xE0000000) return 0x80004457;
    if (n < 12 || (s = (unsigned int)(n - 12) / 6, s < 7) || (s -= 6, q == 0)
        || (k == (int)0xE0000000 && s != *(u16 *)(q + 0xA))) return 0x80004457;
    for (i = 0; i < 1; i++) {
        if (D_006452D4->s->entry[i].a == 0) break;
    }
    if (i == 1) return 0x80004557;
    size = GET32(p + 4);
    a = GET32(p + 8);
    b = GET32(p + 12);
    c = GET32(p + 16);
    d = GET32(p + 20);
    D_006452D4->s->entry[i].used = 0;
    D_006452D4->s->entry[i].a = p + a;
    D_006452D4->s->entry[i].b = p + b;
    D_006452D4->s->entry[i].size = size;
    D_006452D4->s->entry[i].kind = 4;
    D_006452D4->s->entry[i].c = p + c;
    D_006452D4->s->entry[i].d = p + d;
    D_006452D4->s->entry[i].q08 = q + 8;
    D_006452D4->s->entry[i].q0C = q + 12;
    D_006452D4->s->entry[i].count = (u16 *)(q + 10);
    if (k == 0) *D_006452D4->s->entry[i].count = s;
    D_006452D4->s->entry[i].data = (u8 *)(*D_006452D4->s->entry[i].count * 4 + (int)q + 0x24);
    if (k == 0) {
        func_004C16C8(D_006452D4->s, i);
        func_004C4B98(0xE0000000, q);
    } else {
        func_004C14A0(D_006452D4->s, i, 1);
    }
    D_006452D4->s->count++;
    return i;
}
